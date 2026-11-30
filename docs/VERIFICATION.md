# Source-port verification · 16 November 2026

## Switch 2 launch fix · 30 November 2026

The first installed NRO returned to HBMenu. The linked OunceVK WSI advertises
`0x13` for swapchain image usage: color attachment, transfer source and
transfer destination. NXKit previously required `0x97`, which includes
sampling and input attachments. The updated build renders to a Graphite
texture and copies to the acquired swapchain image on the GPU when direct
rendering is unavailable. The Switch 2 NRO rebuilt and ReManga model tests
passed. A physical launch remains unverified. The next attempted launch
writes renderer output to `/switch/ReManga-startup.log` once main is reached.

## Switch 2 kaiHEN build · 29 November 2026

Built the Release NRO with devkitA64 15.2.0, libounce 20261127, OunceVK
20261123.1 and Graphite/Vulkan Skia from the pinned source. The ELF is
AArch64 with no dynamic library dependencies. Inspected the NRO header,
icon, NACP and RomFS. Each of the four Inter fonts, its license and the
118-certificate CA bundle matched its source bytes. Portable search and
toolbar fallback icons are also embedded. ReManga model tests passed.
Launch, rendering, input and HTTPS remain unverified on a physical Switch 2.

## Portable glass shader preparation · 29 November 2026

The macOS glass-container and navigation suites passed with the shared
preparation path. The arm64 iPhone app built. The changed source compiled
with the Android arm64 NDK and devkitA64, and devkitA64 linked a minimal
Switch executable using the same C++ future and worker APIs. Android and
Switch renderer execution and timing remain unverified.

## Interactive search field contents · 29 November 2026

The navigation regression records the field content's raster drawing position
during a routed glass press and after release. It verifies that the field
contents follow the glass, the backdrop fades independently on activation,
and Clear and the trailing X each respond to their own touch. The navigation,
collection/search, gesture, glass-container and scroll-edge suites and
ReManga model tests passed. Xcode signed, installed and launched the updated
arm64 build on `iPhone Pro XITRIX`.

On the installed build (iPhone 15 Pro Max, iOS 27.2), one search activation
initially showed a blinking caret without a visible software keyboard. LLDB
confirmed that SDL's UIKit field was first responder and had received a
347-point keyboard frame. The keyboard appeared after resuming. It also
opened on the first tap after a fresh launch without the debugger and after
foregrounding with search open. A native key updated the query. Return hid
the keyboard while keeping the results open, and tapping the field brought
it back. The cause of the initial missing keyboard remains unconfirmed.

## Interaction hitch profile on iPhone · 29 November 2026

The RelWithDebInfo build ran on an iPhone 15 Pro Max with iOS 27.2, a 120 Hz
display and Low Power Mode off. The replay opened and dismissed search at
the top and after scrolling, scrolled the Catalog, Details and Chapters,
exercised an animated Details push and pop and an interactive edge pop,
and visited History, Downloads and Profile. It used SDL finger events for
drags and the app's responder and controller paths for the other actions.
The phone reported successful edge pop and an unchanged offset when closing
search after scrolling. The empty library tabs supplied tab-switch coverage.

| Measurement | Before | After |
| --- | ---: | ---: |
| CPU render phase of the first focused search frame | 108–112 ms | 2.6–2.7 ms |
| Peak layout pass on opening Chapters | 58–72 ms | 35–45 ms |
| Details palette extraction on the main thread | 266–267 ms | Moved to the asset worker |

The first search render spent 106 ms compiling the two-member SkSL program.
The final first-focus frame still spent 25 ms on Metal submission. In the
debugger-attached run, the first native keyboard activation alone took 1.4 s
and later activations took 66–68 ms. The final replay measured 8.3 ms median
presentation intervals for Catalog, Details and Chapters scroll. The 95th
percentile in those phases was 16.7 ms. Details push and dismissal of search
while scrolling still had isolated intervals of 42–50 ms. These are frame
diagnostics from the scripted phases, with pauses above 125 ms excluded from
interval summaries. Natural refresh-rate changes can contribute to the
remaining intervals.

Six macOS suites passed for label and symbol configuration, the dispatch
queue, collection/search, scroll edges, navigation and glass containers.
ReManga model tests passed. Forty-five palette comparisons at 1×, 2× and 3×
produced the same colors as the original sampler. The iPhone replay checked
cached symbol metrics, scale separation and independent image wrappers.
Xcode signed, installed and launched the regular optimized build on the
same iPhone after the replay.

## Search dismissal and scroll position · 29 November 2026

On the iPhone 18 Pro Simulator, closing Catalog search at the top restored the large title and search field. After scrolling, closing search showed the inline title and kept the manga covers at the same vertical positions. The macOS navigation regression verifies that the content stays in place and the large title stays hidden during dismissal, even one point below the top. The macOS navigation, scroll-edge and collection/search suites, ReManga model tests, and arm64 iPhone build passed. Xcode signed, installed and launched the updated build on `iPhone Pro XITRIX`.

## Top scroll pocket during search · 29 November 2026

The macOS scroll-edge and navigation suites and ReManga model tests passed. The raster test compares active search with and without the soft pocket and confirms identical content beneath the search row, with filtering still visible above it. Dismissal restores the 12-point extension. The signed arm64 iPhone build passed.

## 12-point soft scroll edges · 29 November 2026

The macOS scroll-edge and navigation suites and ReManga model tests passed with the 12-point extension. Xcode signed, installed and launched the update on `iPhone Pro XITRIX`.

## Vertical soft scroll edges · 29 November 2026

The macOS scroll-edge and navigation suites and ReManga model tests passed. The raster check verifies reduced contrast at the original chrome boundary and sharp content beyond the 20-point extension. Geometry checks cover unclipped and viewport-clipped extents, style resolution, and activation at the first point of actual occlusion. The arm64 iPhone build passed.

## Shared search glass · 29 November 2026

ReManga model tests and five focused macOS suites passed for navigation, collection/search, button, gesture and glass-container behavior. The navigation test routes touches through the window to both controls and verifies independent glass deformation, text-field action delivery and dismissal through the X. Xcode signed, installed and launched the updated app on `iPhone Pro XITRIX` (iPhone 15 Pro Max, iOS 27.2), where opening search displayed both glass surfaces and the keyboard. The iPhone 18 Pro Simulator run verified that tapping the field opens the keyboard and tapping X dismisses it.

## Search activation and editing · 29 November 2026

Ran the Swift reference at `720f8e9` and the updated port on the iPhone 18 Pro Simulator (iOS 27.0, light appearance, 402×874 points). Compared recordings of opening and closing empty Catalog search frame by frame. Both moved the field from y=168 to y=62 while the Catalog rose with it, replaced the title and navigation actions with a search-only row, and settled with a 44-point glass X. The port's Simulator recording skips early activation frames, especially on first focus. The native title also returns later during dismissal.

Verified that the port shows the caret before the empty placeholder and toggles it about every half second. The iOS keyboard entered a query and updated the Catalog, inline clear kept the keyboard open, and the glass X dismissed the keyboard and restored the Catalog without a blank frame on empty dismissal.

ReManga model tests and the macOS navigation, collection/search and button tests passed. The full interactive-navigation suite still reported the baseline glass-width assertion. The arm64 iPhone build and iPhone 18 Pro Simulator run passed.

## Search push and pop · 29 November 2026

The model, collection/search and navigation tests passed. A focused interactive search run passed for swipe reversal, commit, cancellation and restoration of a previously scrolled search field. The full interactive navigation suite reported one glass-width assertion in both the unchanged baseline and the updated build. The arm64 iPhone build passed, and Xcode installed and launched the update on `iPhone Pro XITRIX`. The on-device transition frames were not captured.

## Search collapse timing · 29 November 2026

ReManga model tests and the macOS navigation, collection/search and button tests passed. The navigation tests verify that the capsule shrinks at the first point of scroll, the icon and text reach zero opacity halfway through collapse, and expansion reverses the fade. Xcode produced a signed iPhone build. It could not reach the paired iPhone over the local network during deployment, so the latest build was not verified on device.

## Catalog search collapse · 28 November 2026

ReManga model tests and the macOS `UIKitNavigationTests`, `UIKitCollectionListSearchTests` and `NXKitButtonTests` passed. The navigation regression exercises both collapse stages, pinned search, reverse expansion, symmetric clipping of full-size centered text and symbols, and Clear and Cancel hit targets. Xcode rebuilt, signed, installed and launched the clipping update on the paired device `iPhone Pro XITRIX` using the iPhoneOS 27.1 SDK. Xcode reported a new running process after installation. The intermediate frames have no matched native Simulator or physical-device capture.

## Idle button rendering · 28 November 2026

The supplied patch applies to NXKit `be5081a` and passes the reverse application check. ReManga model tests passed. The existing macOS `NXKitButtonTests` binary from the patch session passed 1,494 cases after all three patched UIButton source files were confirmed byte-for-byte identical to its build checkout.

An arm64 ReManga build against the iPhoneOS 27.1 SDK succeeded with CMake/Ninja and the existing iOS Skia archives. The standard Xcode build stopped because the sandbox denied writes to DerivedData. No physical-device run or idle refresh-rate measurement was performed for this checkout.

## Source-port baseline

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
