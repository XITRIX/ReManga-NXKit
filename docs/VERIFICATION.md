# Source-port verification · 16 November 2026

Reference: the native ReManga working tree based on `720f8e9`, including its existing user changes, which were left untouched. SDK base: `1e613eb3`; the consumer applies `patches/NXKit-source-port.patch`. Both repositories remain uncommitted. The earlier prototype's macOS/physical-iPhone results do not verify this source rewrite.

## Earlier source-port verification

The following results predate the current cell and SDK parity edits. They establish the earlier source-port baseline; they do not verify the current working tree until the relevant checks are rerun.

| Check | Result and scope |
| --- | --- |
| Portable application model/transport tests | PASS, `scripts/test.sh` / CTest. Parsing, storage round trips, URL/encoding and bounded transport retry behavior. |
| UIKit regression executables | PASS: Core collection, shape/gradient, label configuration, layout pass, scroll indicators; UIKit collection/list/search, navigation and corner rendering. Includes self-sizing/reuse, snapshots/tree state, editing/swipe dispatch, alerts/toolbar, traits/margins and inactive-tab initial large-title state. |
| iOS simulator build/install | PASS, arm64 RelWithDebInfo, iPhone 17 Pro / iOS 27; 402x874 logical points at scale 3. UIKitCore and XITRIXUIKit linked, NX-style module disabled. |
| Simulator source-controller smoke | PASS: 30 catalog items / 12 materialized views, all 225 chapters, 48 reader pages and a decoded visible image, persisted history, complete download, offline manifest and actual offline-reader image rendering (`offline_ui=1`). |
| Switch build | PASS, Release `build/switch/ReManga.nro`, shared source controllers and UIKit-only linkage. No Switch hardware run is claimed. |
| Standalone SDK patch | Forward application and reverse checking against a clean archive of the pinned SDK pass. Applying through the consumer script is idempotent. |

The smoke traverses source controllers/view models and switches all four tabs. It uses public read-only service requests and local application storage; it performs no login, vote, purchase, posting or remote bookmark mutation. A test chapter download is removed afterward only if it did not exist before the test. Simulator traversal is in-process, not an end-to-end touch/keyboard automation test.

That eight-executable run passed without concurrent platform compilation. Earlier, the navigation executable passed in isolation after a concurrent-build run failed its pre-existing “incoming title and content share their slide clock” timing assertion. No assertion tolerance was changed. This indicates a timing-sensitive check under load; it is retained as an observed test limitation.

## Current working-tree validation

A signed build was installed on the iPhone 15 Pro Max and a normal launch succeeded. The physical `--smoke` invocation timed out while waiting for the offline-reader presentation; its cause is not diagnosed, so it does not verify the complete device flow. Testing remains Simulator-only. A later explicit request authorizes installing the current app on the iPhone in the background; the installation is recorded below separately from runtime testing.

The current source cell audit restored Profile label visibility/color, avatar binding and selection eligibility; shared History/Downloads cell layout/tint; and DownloadDetails deletion eligibility/chapter ordering. The final validation below covers current source builds, unauthenticated captures and focused regressions. Authenticated Profile coverage remains unverified.

## Native comparison

Native and port captures are retained under `docs/reference/` and `docs/verification/source-port-*.png`. Native hierarchy measurements are recorded in [MEASUREMENTS.md](reference/MEASUREMENTS.md). The native app was built from the existing Swift working tree into this project's ignored `build/reference` directory. No Swift reference source is linked into the port.

Compared Catalog, Profile, Details and the chapter-0 payment reader in dark appearance on the same simulator. Fixed shared UIKit defects found by that comparison: provisional zero-size large-title collapse, grouped outer margins, Retina self-sizing traits, header separators, initial explicit-inset anchoring and default tab symbol metrics and controller-root attachment preserving child trait overrides on a cold launch. Catalog balancing now preserves fitting Unicode words, and paragraph gaps convert Skia UTF-16 line positions to attributed UTF-8 byte ranges; Cyrillic/CJK/emoji regressions pass. Profile now starts with the native 106-point bar, -168 content offset and 16-point outer group insets. The native catalog capture contains some unloaded cover placeholders; image loading state is not a geometry comparison.

The settled native Profile hierarchy measures content height 492.6667 and 48-point unauthenticated rows. Its earlier 496-point/49.6667-row capture was transient. The port's rounded 493-point content measurement is not evidence of a remaining 3-point source gap, and no compensating row height was added.

**Pixel parity is not achieved.** List accessories/separators/materials and Catalog multilingual wrapping require matched review. Details text fallback, header position, paragraph layout and fluid-gradient appearance require further native comparisons. Full auth/account flows and NewManga/MangaDex adapters are unported. See [PARITY.md](PARITY.md) and [DECISIONS.md](DECISIONS.md) for the screen ledger and minimum SDK implementation boundaries. Superseded prototype screenshots are isolated under `verification/superseded-prototype/` and are not evidence for the source port.

New per-screen captures are collected under `verification/parity/native/` and `verification/parity/port/`. The offline [comparison report](verification/parity/index.html) lists capture presence separately from explicit visual review, with state differences and raw hierarchy links in its editable [manifest](verification/parity/manifest.json). Missing scenes and behavior checks remain unverified. Native capture names `filters-collapsed` and `reader-chapter0` map to the report scenarios `filters` and `reader` without changing the raw files.

## Runtime limits and prerequisites

SDL's iOS host still emits two unbalanced appearance-transition warnings at startup. The earlier Simulator source smoke completed, but the backend lifecycle warning remains unresolved. The current device smoke timed out as recorded above. Switch hardware/focus/network behavior, direct touch/IME, rotation, accessibility, offline cold restart and long-session memory behavior remain unverified. The Simulator GUI application is absent from this Xcode installation; testing uses the booted runtime, `simctl` and framebuffer captures.

HTTPS certificate validation remains enabled. With the user's explicit approval, the Mac's existing Perimeter81 public CA was added only to this simulator's trust store for its configured proxy. No CA is bundled and no certificate bypass is implemented. Eligible transient GET transport failures have bounded retries; permanent errors and access restrictions are not retried.

Skia platform archives are build prerequisites. The current Apple builds use runtime Metal shaders (`REMANGA_METAL_CACHE=OFF`); the optional offline Metal Toolchain is unavailable. Switch Skia archives were rebuilt from the pinned source. No tracked runtime/build path depends on the sibling SDK checkout.

The retained [test output and artifact checksums](verification/source-port-results.txt) identify the earlier source-port verification run, not the current working-tree edits.

## Reproduction

```sh
./scripts/test.sh
./scripts/build.sh simulator
./scripts/smoke-simulator.sh booted
./scripts/build.sh switch
```

To reproduce SDK regressions, enable `UIKITCORE_BUILD_TESTS` and `UIKIT_BUILD_TESTS` in an SDK desktop build, then build/run `UIKitCoreCollectionTests`, `UIKitCoreShapeGradientTests`, `UIKitCoreLabelConfigurationTests`, `NXKitLayoutPassTests`, `NXKitScrollViewIndicatorTests`, `UIKitCollectionListSearchTests`, `UIKitNavigationTests` and `NXKitCornerRenderingTests`. The source port is not presented as a complete UIKit compatibility test suite.

After installation, `xcrun simctl launch --terminate-running-process booted ru.xitrix.remanga.nxkit --capture=profile` selects Profile for capture. Other capture targets are `details`, `chapters`, `comments`, `reader` (chapter 0 payment state) and `reader-page` (available chapter). Ordinary launches open the original root flow.

## Final parity-pass validation — 17 November 2026

- Current Simulator arm64 build/install: PASS, iPhone 17 Pro iOS 27, 402×874 points at 3×. Only UIKitCore and XITRIXUIKit components are linked.
- Source-controller Simulator smoke: PASS, 30 catalog items / 12 materialized cells, 225 chapters, 48 pages, decoded visible image, download persistence and offline source reader image rendering (`REMANGA_SMOKE PASS source_pages=48 decoded=1 download=1 offline=1 offline_ui=1`). This is in-process controller traversal, not end-to-end touch automation.
- Nine focused SDK suites pass: Core collection, UIKit collection/list/search, Core sheet presentation, UIKit sheet presentation, toolbar overflow, navigation, UIButton (1493 cases), layout pass and scroll indicators. The two sheet/list appearance suites were rebuilt and rerun after the final corrections. Portable model/transport CTest passes, including escaped comment HTML regression.
- Final Switch Release NRO build: PASS. Hardware execution, controller focus and network behavior remain unverified.
- Signed current iPhone 15 Pro Max build/install: PASS. Installation only after the explicit background-install request; no new physical launch or test is claimed. The earlier physical smoke timeout remains unresolved.
- Thirteen native/port pairs reviewed with differences; two scenarios lack native captures. Raw images, state notes, hierarchies and capture hashes are in the [comparison report](verification/parity/index.html). Active search still differs materially.
- Canonical and consumer SDK source bytes match. The exported patch applies forward and reverses cleanly against the pinned base; whitespace checks pass.

The final two changes affect sidebar accessory geometry and maximum sheet appearance; the full online/offline smoke predates those appearance-only corrections. Captures and focused regressions verify the affected paths afterward. Native slide transitions, keyboard/tablet sheet behavior, exact text/symbol/material rendering, complete authentication and two alternative providers remain incomplete. Final artifact hashes and compact retained test evidence are in [parity-pass-results.txt](verification/parity-pass-results.txt).
