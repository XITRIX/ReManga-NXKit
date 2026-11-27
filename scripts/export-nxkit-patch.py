#!/usr/bin/env python3
"""Export the related SDK changes from a development checkout, without staging it.
Usage: python3 scripts/export-nxkit-patch.py /path/to/NXKit
Runtime builds consume the generated patch only, never this checkout path.
"""
import difflib
import hashlib
from pathlib import Path
import subprocess
import sys

sdk = Path(sys.argv[1]).resolve()
app = Path(__file__).resolve().parents[1]
def git(*args, allowed=(0,)):
    result = subprocess.run(["git", "-C", str(sdk), *args], capture_output=True)
    if result.returncode not in allowed:
        raise RuntimeError(result.stderr.decode())
    return result.stdout

base = git("rev-parse", "HEAD").decode().strip()
parts = [git("diff", "HEAD", "--binary", "--", "UIKitCore", "UIKit")]
for name in git("ls-files", "--others", "--exclude-standard", "UIKitCore", "UIKit").decode().splitlines():
    parts.append(git("diff", "--no-index", "--binary", "--", "/dev/null", name, allowed=(0, 1)))

# Keep unrelated documentation edits out of the consumer patch. Export the
# source-port audit and only the compatibility rows changed for this exercise.
original = git("show", "HEAD:UIKIT_API_PROGRESS.md").decode()
current = (sdk / "UIKIT_API_PROGRESS.md").read_text()
keys = ["| `UIFont` and font descriptors |", "| Editable text:",
        "| `UICollectionView`, cells and basic layouts |", "| `UIActivityIndicatorView` and `UIProgressView` |",
        "| `UISearchBar` or search-field composition |", "| `UIAlertController` / actions |",
        "| `UIToolbar` and general bar items |", "| Advanced attributed text and text attachments |"]
rows = {key: next(line for line in current.splitlines() if line.startswith(key)) for key in keys}
lines = original.splitlines()
for index, line in enumerate(lines):
    if line.startswith("- Last audited:"):
        lines[index] = next(value for value in current.splitlines()
                            if value.startswith("- Last audited:"))
    elif line.startswith("- NXKit revision:"):
        lines[index] = f"- NXKit revision: **working tree after `{base[:8]}`**"
    for key, replacement in rows.items():
        if line.startswith(key):
            lines[index] = replacement
            break
sheet_row = next(line for line in current.splitlines()
                 if line.startswith("| `UISheetPresentationController` and automatic sheets |"))
if not any(line.startswith("| `UISheetPresentationController` and automatic sheets |") for line in lines):
    modal_index = next(index for index, line in enumerate(lines)
                       if line.startswith("| Modal `present` / `dismiss`"))
    lines.insert(modal_index + 1, sheet_row)
tracker = "\n".join(lines) + "\n\n" + current[current.index("## ReManga source-port correction"):]
parts.append("".join(difflib.unified_diff(original.splitlines(True), tracker.splitlines(True),
    fromfile="a/UIKIT_API_PROGRESS.md", tofile="b/UIKIT_API_PROGRESS.md")).encode())
(app / "patches/NXKit-source-port.patch").write_bytes(b"".join(parts))
(app / "patches/README.md").write_text(f"# NXKit source-port patch\n\nBase: `{base}` from the official NXKit submodule.\n\nThe patch contains the UIKit/Core additions, focused regression harnesses and related API-progress audit. `scripts/apply-nxkit-patch.sh` is idempotent and rejects conflicting local changes. No published SDK revision is implied.\n")
# The consumer already has the copied SDK changes during development. Its
# untouched progress tracker is brought to the exact exported patch state.
consumer = app / "ThirdParty/NXKit/UIKIT_API_PROGRESS.md"
manifest=app / "patches/SDK_TRACKER_SHA256"
expected=manifest.read_text().strip() if manifest.exists() else ""
if consumer.read_text() in (original, tracker) or hashlib.sha256(consumer.read_bytes()).hexdigest()==expected:
    consumer.write_text(tracker)
    manifest.write_text(hashlib.sha256(consumer.read_bytes()).hexdigest()+"\n")
else:
    raise RuntimeError("Consumer tracker has independent edits; merge it manually.")
print(f"Exported {sum(map(len, parts))} patch bytes against {base}")
