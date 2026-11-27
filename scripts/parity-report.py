#!/usr/bin/env python3
"""Build an offline, read-only native/port screenshot comparison report.

Usage: python3 scripts/parity-report.py
Captures: docs/verification/parity/{native,port}/<screen>.png
The editable manifest records review findings; capture presence never implies parity.
No app is launched and no image pixels are modified or scored.

Edit screens.<id>.native_state, port_state and differences to record conditions.
review_status is unverified, reviewed-with-differences, or
reviewed-no-known-difference; these are explicit review records, never inferred.
Additional screens may be added to the manifest without changing this script.
Optional native_capture_aliases/port_capture_aliases list alternate capture stems.
"""
import argparse
import html
import hashlib
import json
import os
from pathlib import Path
import re
import struct
from datetime import datetime
from urllib.parse import quote
from zoneinfo import ZoneInfo


APP = Path(__file__).resolve().parents[1]
ORIGINAL = APP.parent / "ReManga"
DEFAULT_ROOT = APP / "docs/verification/parity"


def mapping(stem):
    return {"original": stem + ".swift", "port": stem + ".cpp"}


CATALOG = "ReManga/Screens/Catalog/CatalogViewController"
LIST_CELL = "ReManga/Screens/Downloads/Cells/DownloadsMangaCell/ListViewMangaCell"
PROFILE = "ReManga/Screens/Profile/ProfileViewController"
FILTERS = "ReManga/Screens/CatalogFilters/CatalogFiltersViewController"
DETAILS = "ReManga/Screens/MangaDetails/Thin/MangaDetailsViewController_Thin"
READER = "ReManga/Screens/MangaReader/MangaReaderViewController"


def scene(title, scenario, paths, differences=()):
    return {
        "title": title,
        "scenario": scenario,
        "review_status": "unverified",
        "native_state": "Record content, scroll position and lifecycle state.",
        "port_state": "Record content, scroll position and lifecycle state.",
        "source_files": [mapping(path) for path in paths],
        "differences": list(differences),
    }


SCREENS = {
    "catalog": scene(
        "Catalog", "Expanded title, resting top offset, same order and first title.",
        [CATALOG, "ReManga/Screens/Catalog/Cells/MangaCell/MangaCell"],
        ["Cover-loading state and live title order must match before pixel review."]),
    "catalog-scrolled": scene(
        "Catalog after scrolling", "Same content offset and settled collapsed navigation state.",
        [CATALOG], ["Check title/search collapse, scroll-edge material and tab overlap."]),
    "history": scene(
        "History", "Same populated/empty state, titles, chapters and recent-item order.",
        ["ReManga/Screens/History/HistoryViewController", LIST_CELL],
        ["Different saved history is a data-state mismatch, not a layout measurement."]),
    "downloads": scene(
        "Downloads", "Same completed/in-progress chapter population.",
        ["ReManga/Screens/Downloads/DownloadsViewController", LIST_CELL],
        ["Reactive queue and in-progress download coverage must be recorded separately."]),
    "profile": scene(
        "Profile", "Unauthenticated groups, same backend/tint, settled appearance refresh.",
        [PROFILE, "ReManga/Screens/Profile/Cells/ProfileAccountCell/ProfileAccountCell",
         "ReManga/Screens/Profile/Cells/ProfileUserAccountCell/ProfileUserAccountCell"],
        ["Settled native Profile content height is 492.6667 points with 48-point unauthenticated rows. The initial 496-point/49.6667-row capture was transient, not a remaining source-layout gap.",
         "Compare cold and settled lifecycle states separately; native initial row estimates can change after refresh.",
         "Unauthenticated captures do not verify account/avatar flows."]),
    "filters": scene(
        "Catalog filters", "Same initial filter selection, all compared groups collapsed.",
        [FILTERS, "ReManga/Screens/CatalogFilters/Cells/CatalogFilterHeaderCell/CatalogFilterHeaderCell"],
        ["Record sheet presentation, clear-button enabled state and selected filters."]),
    "filters-expanded": scene(
        "Expanded filters", "Same expanded group and selection; compare outline and row interaction.",
        [FILTERS, "ReManga/Screens/CatalogFilters/Cells/CatalogFilterItemCell/CatalogFilterItemCell"],
        ["A matching screenshot alone does not verify expand/collapse, selection persistence or clear behavior."]),
    "details": scene(
        "Manga details", "Same title, description segment, loaded high-resolution cover and top offset.",
        [DETAILS, "ReManga/Screens/MangaDetails/Cells/MangaDetailsDescriptionTextCell/MangaDetailsDescriptionTextCell"],
        ["Animated gradient phases, live counters and multilingual fallback may differ.",
         "Match expanded/collapsed description state and paragraph content."]),
    "chapters": scene(
        "Chapters", "Same title/branch, chapter order, scroll offset and editing state.",
        [DETAILS, "ReManga/Screens/MangaDetails/Cells/MangaDetailsChapterCell/MangaDetailsChapterCell"],
        ["Record paid/read/selected/downloading row state and menu state."]),
    "comments": scene(
        "Title comments", "Same title, loaded comment page, reply expansion and scroll position.",
        [DETAILS, "ReManga/Screens/MangaDetails/Cells/MangaDetailsCommentCell/MangaDetailsCommentCell"],
        ["Comments, relative dates and votes are live data; identify matching rows before measuring."]),
    "reader": scene(
        "Paid-chapter reader", "Same chapter and payment-overlay state, visible header and toolbar.",
        [READER, "ReManga/Screens/Overlays/MangaPayment/MangaPaymentViewController"],
        ["Record chapter, price, account balance, action availability and live like count.",
         "A paid overlay does not verify a purchase or authenticated actions."]),
    "reader-page": scene(
        "Reader pages", "Same available chapter/page, decoded image, zoom and bar visibility.",
        [READER, "ReManga/Screens/MangaReader/Cells/MangaReaderPageCell/MangaReaderPageCell"],
        ["Compare tap/scroll chrome behavior and pinch/reset separately from a still capture."]),
    "reader-comments": scene(
        "Reader comments", "Same chapter comments, composer text, keyboard and presentation state.",
        ["ReManga/Screens/MangaReaderComments/MangaReaderCommentsViewController"],
        ["Record sheet geometry, footer safe area, keyboard avoidance and reply state."]),
    "color-picker": scene(
        "Color picker", "Same selected color, appearance, presentation and picker mode.",
        ["ReManga/Screens/Profile/Cells/ProfileColorPickerCell/ProfileColorPickerCell"],
        ["The portable RGBA-slider picker is a minimum scenario implementation; native grid/spectrum parity remains unimplemented."]),
    "search": scene(
        "Search", "Same query, focus and keyboard state; wait for throttled search completion.",
        [CATALOG],
        ["Empty active search and populated results are separate states. Record cancel/clear and keyboard behavior."]),
}
SCREENS["reader-page"]["native_capture_aliases"] = ["reader-second-title-settled"]
SCREENS["search"]["native_capture_aliases"] = ["catalog-search"]
SCREENS["filters"]["native_capture_aliases"] = ["filters-collapsed"]
SCREENS["reader"]["native_capture_aliases"] = ["reader-chapter0"]
SCREENS["details"]["native_capture_aliases"] = ["details-description"]
SCREENS["chapters"]["native_capture_aliases"] = ["details-chapters"]
SCREENS["comments"]["native_capture_aliases"] = ["details-comments"]


SOURCE_AUDIT_CHANGES = [
    {"finding": "Profile currency uses the source systemGreen color and nil-or-empty visibility; account subtitles use the same visibility rule.",
     "evidence": "ProfileUserAccountCell.xib and UILabel+Extensions.swift", "validation": "Source audit; matched runtime validation required."},
    {"finding": "Profile avatar binding now loads through injected Services, preserves scaleAspectFit, and rejects stale reuse callbacks.",
     "evidence": "ProfileUserAccountCell.swift imageUrl binding and XIB content mode", "validation": "Source audit; authenticated profile coverage remains unverified."},
    {"finding": "Profile user-account selection requires a bound action, matching the source MvvmSelectable predicate.",
     "evidence": "MvvmSelectable.swift canBeSelected and ProfileUserAccountViewModel", "validation": "Source audit; current-build interaction verification pending."},
    {"finding": "History/download list sizing uses live content margins and the viewport after UIKit accessory layout; tall-row covers and badges remain centered and backend logos use the source label tint.",
     "evidence": "ListViewMangaCell.xib stack alignment, spacing and source image dimensions", "validation": "Source audit; compare populated rows and long titles."},
    {"finding": "DownloadDetails does not offer deletion for in-progress rows, and numeric chapter labels use natural ordering instead of floating-point sorting.",
     "evidence": "DownloadDetailsViewController.swift canSelectItem guard and DownloadDetailsViewModel.swift localizedStandard comparators", "validation": "Source audit; in-progress interaction and general locale collation remain separate checks."},
]


def default_manifest():
    return {
        "schema_version": 1,
        "capture_context": {
            "reference": "Original native working tree based on 720f8e9; source left untouched.",
            "sdk": "NXKit base 1e613eb3 plus the source-port patch.",
            "device": "iPhone 17 Pro Simulator / iOS 27",
            "appearance": "dark",
            "native_scale": 3,
            "port_scale": 3,
        },
        "source_audit_changes": SOURCE_AUDIT_CHANGES,
        "screens": SCREENS,
    }


def png_size(path):
    """Read IHDR dimensions and the completion marker without decoding pixels."""
    try:
        with path.open("rb") as stream:
            data = stream.read(24)
            stream.seek(-12, os.SEEK_END)
            trailer = stream.read(12)
        if (len(data) != 24 or data[:8] != b"\x89PNG\r\n\x1a\n"
                or data[8:16] != b"\x00\x00\x00\x0dIHDR"
                or trailer != b"\x00\x00\x00\x00IEND\xaeB\x60\x82"):
            return None
        width, height = struct.unpack(">II", data[16:24])
        return (width, height) if width and height else None
    except (OSError, ValueError):
        return None


def esc(value):
    return html.escape(str(value), quote=True)


def href(path, output):
    return quote(os.path.relpath(path, output.parent).replace(os.sep, "/"), safe="/")


def file_link(path, output, label):
    if not path.is_file():
        return f'<span class="absent">{esc(label)} — file missing</span>'
    return f'<a href="{esc(href(path, output))}">{esc(label)}</a>'


def tree_path(root, side, keys):
    candidates = [root / side / name for key in keys for name in
                  (key + ".tree.txt", key + "-tree.txt", key + "-tree.log", key + "/tree.txt", key + ".txt")]
    return next((p for p in candidates if p.is_file()), candidates[0])


def capture(root, side, key, scale, output, aliases=()):
    keys = [key, *aliases]
    if any(not isinstance(k, str) or not re.fullmatch(r"[a-z0-9]+(?:-[a-z0-9]+)*", k) for k in keys):
        raise ValueError(f"Invalid {side} capture alias for {key}")
    paths = [root / side / (k + ".png") for k in keys]
    path = next((p for p in paths if p.is_file()), paths[0])
    size = png_size(path)
    note = "Capture missing — unverified" if not path.exists() else "PNG metadata missing/incomplete — unverified"
    width, height = size or (1206, 2622)
    point_width, point_height = width / scale, height / scale
    if size:
        picture = f'<a href="{esc(href(path, output))}" title="Open raw {side} capture"><img loading="lazy" src="{esc(href(path, output))}" width="{width}" height="{height}" alt="{esc(side)} capture for {esc(key)}"></a>'
        stamp = datetime.fromtimestamp(path.stat().st_mtime, ZoneInfo("Europe/Malta")).isoformat(timespec="seconds")
        label = f"{width} × {height} px · {point_width:g} × {point_height:g} pt at configured {scale:g}× · file updated {stamp}"
    else:
        picture = f'<div class="placeholder">{esc(note)}</div>'
        label = note
    frame = f'<figure class="frame {side}" style="--point-width:{point_width:g}px;--point-height:{point_height:g}px">{picture}</figure>'
    tree_keys = [path.stem, *[k for k in keys if k != path.stem]]
    metadata = f'<div><strong>{"Original UIKit" if side == "native" else "NXKit port"}</strong><p>{esc(label)}</p><p>Source file: <code>{esc(side + "/" + path.name)}</code></p><p>{file_link(path, output, "Raw PNG")} · {file_link(tree_path(root, side, tree_keys), output, "View tree")}</p></div>'
    return size, frame, metadata, point_width, point_height


def strings(items):
    return "<ul>" + "".join(f"<li>{esc(item)}</li>" for item in items) + "</ul>" if items else '<p class="muted">No findings recorded. This does not imply equivalence.</p>'


def section(key, data, context, root, output):
    native_scale = float(data.get("native_scale", context.get("native_scale", 3)))
    port_scale = float(data.get("port_scale", context.get("port_scale", 3)))
    if not (0 < native_scale <= 8 and 0 < port_scale <= 8):
        raise ValueError(f"Invalid capture scale for {key}")
    ns, nf, nm, nw, nh = capture(root, "native", data.get("native_capture_stem", key), native_scale, output, data.get("native_capture_aliases", []))
    ps, pf, pm, pw, ph = capture(root, "port", key, port_scale, output, data.get("port_capture_aliases", []))
    paired = bool(ns and ps)
    matched = paired and ns == ps and native_scale == port_scale
    review = data.get("review_status", "unverified")
    allowed = {"unverified", "reviewed-with-differences", "reviewed-no-known-difference"}
    if review not in allowed:
        raise ValueError(f"Unknown review_status for {key}: {review}")
    stale_review = any(
        not (root / record.get("file", "")).is_file() or
        hashlib.sha256((root / record["file"]).read_bytes()).hexdigest() != record.get("sha256")
        for record in data.get("reviewed_captures", {}).values())
    differences = list(data.get("differences", []))
    if stale_review:
        review = "unverified"
        differences.insert(0, "Capture changed since the recorded review; earlier findings below need rechecking against this PNG.")
    if not paired:
        status, kind = "Unverified — capture missing/unreadable", "missing"
    elif not matched:
        status, kind = "Captured — geometry/scale mismatch", "mismatch"
    elif review == "reviewed-with-differences":
        status, kind = "Reviewed — differences remain", "reviewed"
    elif review == "reviewed-no-known-difference":
        status, kind = "Reviewed — no known difference in this state", "reviewed"
    else:
        status, kind = "Captured — review pending", "captured"
    links = []
    for item in data.get("source_files", []):
        original, port = item.get("original", ""), item.get("port", "")
        entry = f'{file_link(ORIGINAL / original, output, original)}<br>→ {file_link(APP / port, output, port)}'
        original_xib, port_xib = Path(original).with_suffix(".xib") if original else None, Path(port).with_suffix(".xib") if port else None
        if original_xib and port_xib and ((ORIGINAL / original_xib).is_file() or (APP / port_xib).is_file()):
            entry += f'<br>XIB reference: {file_link(ORIGINAL / original_xib, output, str(original_xib))}<br>→ {file_link(APP / port_xib, output, str(port_xib))}'
        links.append(f'<li>{entry}</li>')
    source_links = "<ul class=source-links>" + "".join(links) + "</ul>"
    controls = '<button type="button" class="mode" aria-pressed="false">Overlay</button><label class="mix-label" hidden>Port opacity <input class="mix" type="range" min="0" max="100" value="50"></label>' if matched else '<span class="muted">Overlay requires both captures at matching dimensions and scale.</span>'
    return f'''<section id="{esc(key)}" class="scene" data-kind="{kind}" data-paired="{str(paired).lower()}">
<h2>{esc(data.get("title", key))} <span class="badge {kind}">{esc(status)}</span></h2>
<p>{esc(data.get("scenario", ""))}</p>
<div class="states"><p><strong>Native state:</strong> {esc(data.get("native_state", "Unrecorded"))}</p><p><strong>Port state:</strong> {esc(data.get("port_state", "Unrecorded"))}</p></div>
<div class="capture-meta">{nm}{pm}</div><div class="pair-controls">{controls}</div>
<div class="scroll"><div class="pair" style="--point-width:{nw:g}px;--point-height:{nh:g}px;--mix:.5">{nf}{pf}</div></div>
<details><summary>Source mapping</summary>{source_links}</details>
<details open><summary>Differences and remaining checks</summary>{strings(differences)}</details>
</section>''', paired, kind == "reviewed"


STYLE = """
:root{color-scheme:dark;--zoom:.75;font:15px/1.5 system-ui,sans-serif;background:#101319;color:#ecf0f7}
[hidden]{display:none!important}
*{box-sizing:border-box}body{margin:0}main{max-width:1280px;margin:auto;padding:28px}h1{font-size:30px;margin:0 0 12px}h2{font-size:23px;margin:0 0 12px}h3{font-size:18px}p{margin:7px 0}a{color:#83c4ff;text-decoration-thickness:1px;text-underline-offset:3px}ul{padding-left:22px}.muted,.absent{color:#b0bac9}.absent{font-size:13px}.notice{padding:16px;border:1px solid #566679;border-radius:10px;background:#1a2430}.toolbar{position:sticky;top:0;z-index:3;background:#101319f5;padding:12px 0;display:flex;align-items:center;gap:20px;flex-wrap:wrap;backdrop-filter:blur(12px)}label{display:inline-flex;align-items:center;gap:8px}select,button{font:inherit;color:inherit;background:#263346;border:1px solid #64748b;border-radius:6px;padding:6px 10px}button[aria-pressed=true]{background:#176cb5}nav{display:flex;gap:10px 16px;flex-wrap:wrap;margin:14px 0 24px}.scene{border-top:1px solid #526074;padding:24px 0 30px;scroll-margin-top:90px}.badge{font-size:12px;font-weight:500;display:inline-block;padding:4px 8px;border:1px solid #68788e;border-radius:20px;vertical-align:middle}.missing{border-color:#bf8b52}.reviewed{border-color:#84ad9b}.mismatch{border-color:#d19b75}.states,.capture-meta{display:grid;grid-template-columns:1fr 1fr;gap:20px}.states{padding:10px 0}.capture-meta p{font-size:12px;color:#b7c2d2}.pair-controls{display:flex;align-items:center;gap:18px;min-height:42px}.scroll{overflow:auto;padding-bottom:12px}.pair{display:flex;gap:20px;align-items:flex-start;isolation:isolate}.frame{margin:0;flex:none;width:calc(var(--point-width)*var(--zoom));background:#000}.frame img{display:block;width:100%;height:auto}.placeholder{height:calc(var(--point-height)*var(--zoom));padding:24px;display:grid;place-items:center;border:1px dashed #68788e;background:#1a202b;color:#c3cddd;text-align:center}.pair.overlay{position:relative;display:block;gap:0;width:calc(var(--point-width)*var(--zoom));height:calc(var(--point-height)*var(--zoom))}.pair.overlay .frame{position:absolute;top:0;left:0}.pair.overlay .port{opacity:var(--mix)}details{margin-top:12px;padding:9px 12px;background:#19212c;border-radius:8px}summary{cursor:pointer;font-weight:600}.source-links{font:12px/1.7 ui-monospace,monospace;overflow-wrap:anywhere}footer{margin-top:24px;color:#b7c2d2;font-size:13px}@media(max-width:650px){main{padding:16px}.states,.capture-meta{grid-template-columns:1fr}h1{font-size:25px}}@media print{.toolbar,nav,.pair-controls{display:none}.scene{break-before:page}.scroll{overflow:visible}:root{--zoom:.6}}
"""

JAVASCRIPT = """
document.querySelector('#zoom').addEventListener('input',event=>{document.documentElement.style.setProperty('--zoom',event.target.value/100);document.querySelector('#zoom-value').textContent=event.target.value+'%';});
document.querySelector('#filter').addEventListener('change',event=>{for(const scene of document.querySelectorAll('.scene')){const key=event.target.value;scene.hidden=key==='paired'?scene.dataset.paired!=='true':key==='missing'?scene.dataset.paired==='true':key==='reviewed'?scene.dataset.kind!=='reviewed':false;}});
for(const button of document.querySelectorAll('.mode')){button.addEventListener('click',()=>{const scene=button.closest('.scene');const overlay=scene.querySelector('.pair').classList.toggle('overlay');button.setAttribute('aria-pressed',String(overlay));button.textContent=overlay?'Side by side':'Overlay';scene.querySelector('.mix-label').hidden=!overlay;});}
for(const slider of document.querySelectorAll('.mix'))slider.addEventListener('input',()=>slider.closest('.scene').querySelector('.pair').style.setProperty('--mix',slider.value/100));
"""


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=DEFAULT_ROOT)
    parser.add_argument("--manifest", type=Path, help="Editable JSON; initialized only when absent")
    parser.add_argument("--output", type=Path, help="Defaults to <root>/index.html")
    args = parser.parse_args()
    root = args.root.resolve()
    manifest_path = (args.manifest or root / "manifest.json").resolve()
    output = (args.output or root / "index.html").resolve()
    root.mkdir(parents=True, exist_ok=True)
    output.parent.mkdir(parents=True, exist_ok=True)
    if not manifest_path.exists():
        manifest_path.parent.mkdir(parents=True, exist_ok=True)
        manifest_path.write_text(json.dumps(default_manifest(), ensure_ascii=False, indent=2) + "\n")
    manifest = json.loads(manifest_path.read_text())
    if manifest.get("schema_version") != 1:
        raise ValueError("Expected manifest schema_version 1")
    context = manifest.get("capture_context", {})
    scenes = manifest.get("screens", {})
    cards, paired, reviewed, navigation = [], 0, 0, []
    # Required scenarios remain present even when a custom manifest omits them.
    keys = list(SCREENS) + [key for key in scenes if key not in SCREENS]
    for key in keys:
        if not re.fullmatch(r"[a-z0-9]+(?:-[a-z0-9]+)*", key):
            raise ValueError(f"Invalid scenario identifier: {key}")
        default = SCREENS.get(key, scene(key.replace("-", " ").title(), "Record scenario conditions.", []))
        data = {**default, **scenes.get(key, {})}
        rendered, has_pair, has_review = section(key, data, context, root, output)
        cards.append(rendered)
        paired += has_pair
        reviewed += has_review
        navigation.append(f'<a href="#{esc(key)}">{esc(data["title"])}</a>')
    changes = []
    for change in manifest.get("source_audit_changes", []):
        changes.append(f'<li>{esc(change.get("finding", ""))}<br><span class="muted">Evidence: {esc(change.get("evidence", "Unrecorded"))}. {esc(change.get("validation", "Runtime validation unrecorded."))}</span></li>')
    generated = datetime.now(ZoneInfo("Europe/Malta")).isoformat(timespec="seconds")
    context_html = " · ".join(esc(context.get(key, "Unrecorded")) for key in ["device", "appearance"])
    document = f'''<!doctype html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>ReManga native / NXKit comparison</title><style>{STYLE}</style></head><body><main>
<header><h1>ReManga native / NXKit comparison</h1><p>{context_html}</p><p class="muted">{esc(context.get("reference", "Reference identity unrecorded"))}<br>{esc(context.get("sdk", "SDK identity unrecorded"))}</p></header>
<div class="notice"><strong>Capture coverage is not pixel parity.</strong><p>{paired} of {len(keys)} scenarios have paired PNG metadata and completion markers; {reviewed} are explicitly marked reviewed. Missing captures and unrecorded behavior remain unverified.</p><p>Match content, appearance, device geometry, scroll position, lifecycle and loading state. Clocks, live counters, comments, cached history and gradient phases can differ. This report computes no pixel-perfect percentage and makes no automatic visual-equivalence claim.</p><p>Point sizes below use the manifest's configured scale. PNG dimensions alone do not establish the simulator's logical geometry.</p></div>
<div class="toolbar"><label>Logical-point zoom <input id="zoom" type="range" min="35" max="100" value="75"><output id="zoom-value">75%</output></label><label>Show <select id="filter"><option value="all">All scenarios</option><option value="paired">Paired captures</option><option value="missing">Missing/unreadable captures</option><option value="reviewed">Explicitly reviewed</option></select></label><a href="{esc(href(manifest_path, output))}">Editable findings manifest</a></div>
<nav aria-label="Screens">{' '.join(navigation)}</nav><details><summary>Source-audit changes and validation status</summary><ul>{''.join(changes)}</ul></details>
{''.join(cards)}
<footer><p>Generated {esc(generated)} (Europe/Malta). All captures remain original local files. Overlay is enabled only for equal pixel dimensions and configured scale; opacity blending is a visual aid, not a difference score.</p><p>Regenerate with <code>python3 scripts/parity-report.py</code>. Editing manifest notes or review flags does not change app source or prove behavior. The report works offline and performs no network or UI automation.</p></footer>
</main><script>{JAVASCRIPT}</script></body></html>'''
    output.write_text(document)
    print(f"Wrote {output}: {paired}/{len(keys)} paired captures; {reviewed} explicit reviews")


if __name__ == "__main__":
    main()
