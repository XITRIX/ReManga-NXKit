# Source-port verification · 16 November 2026

## Details tag backgrounds · 3 December 2026

A macOS raster probe rendered the Details tag cell before and after the
change. It reproduced the missing fills and verified tertiary system fill in
light and dark appearance, live inherited tint on the expand pill, rounded
corners, and the regular fill on every tag after expansion. Both fills also
rendered while highlighted. The macOS and iOS Simulator builds and ReManga
model tests passed. CoreSimulatorService was unavailable for a matched iPhone
capture.

Xcode built and signed the arm64 update, and `devicectl` installed it on
iPhone Pro XITRIX (iPhone 15 Pro Max). The phone listed ReManga 0.1.0 (build 1)
after installation.

## Shared NXKit Switch shader baker · 1 December 2026

The libounce Release build produced `ReManga.nro` and the separate
`NXKitShaderBaker.nro`. Adding an unrelated application source left the
renderer ABI unchanged. A separate UIKit consumer configured with the same
renderer produced the same ABI. The ReManga model tests and the NXKit host
checks for cache framing, catalog ordering, runtime-effect identity, and SD
replacement passed. The host importer accepted a synthetic matching bundle
and rejected keys with a mismatched effect catalog. A simulated coverage log
produced the expected replay and runtime miss counts.

FTP installed both NROs under `/switch/` and verified their SHA-256 digests.
The directory had no ReManga build backups or pending shader request. The
standalone baker subsequently completed on the Switch 2 with renderer ABI
`07d17b72cddf`. It exported 3,907,982 bytes of native Vulkan cache data and
129 Graphite keys for a catalog of 19 runtime effects. The bake log reported
zero unkeyed pipelines in its offscreen scenes.

The shared import validated the cache envelope, ABI, and runtime-effect
catalog used by the keys. All three imported files were found byte for byte
in the rebuilt ReManga NRO. The ReManga model tests passed. The FTP staging
file matched the local NRO's SHA-256 before being renamed to
`/switch/ReManga.nro`. The installed size matched and the directory had no
ReManga build backups or pending shader request. Bundled-cache coverage in
the real ReManga UI remains unmeasured.

## Scroll indicator after touch release · 1 December 2026

The macOS raster harness reproduced premature hiding at the end of a smoothed
drag and during the subsequent deceleration. With the shared scroll-view fix,
`ScrollPhysicsTests` and `ScrollIndicatorTests` pass. The fling keeps its
indicator until deceleration completes. The slow release keeps its indicator
until the smoother settles. ReManga model tests pass.

The Switch 2 Release NRO built with devkitA64 and libounce. The build used the
existing shader cache assets. A later FTP upload to `192.168.1.182:5000`
replaced `/switch/ReManga.nro`. The installed file's SHA-256 matched the local
build. The remote directory check found no ReManga build backups or pending
shader request. A physical comparison of the release sequence on Switch 2
and iOS is pending.

## WebP Catalog covers on Switch · 1 December 2026

The public default Catalog page returned 21 WebP and nine JPEG cover bodies,
all with HTTP 200. Three WebP bodies were sent as `application/octet-stream`.
The prior Switch NRO contained JPEG and PNG decoders. All 55 readable cover
bodies in a bounded Switch cache sample were JPEG.

The Horizon build now bundles Skia's pinned libwebp decoder. The desktop
verification decoded all 21 sampled WebP files through `UIImage::fromData`.
The rebuilt Switch 2 executable contains the WebP, JPEG and PNG decoders.
The Release NRO and matching shader request passed FTP SHA-256 readback from
`/switch/`. The ReManga model tests passed. A normal console Catalog run is
pending.

## Details label baselines on Switch 2 · 1 December 2026

The console Album capture `2026120111372300` showed the stats values,
segment titles and Download label elevated within their controls. The
startup log for shader ABI `76073037abbd` confirmed a 1920×1080 drawable
at 1.5× and reported that Inter-Regular could not be loaded. Skia's filename
loader maps files through `sk_fmmap`, which returns null on Horizon.

ReManga now reads bundled font bytes through SDL and logs the active font
family. Shared UILabel splits font leading around the glyphs. The raster
regression draws the screenshot's `135.2K` caption at 1.5× with two otherwise
identical typefaces. Changing the line gap moved the caption before the fix
and now keeps its vertical ink center within one pixel. The text-rendering,
label, navigation and model suites passed.

The updated Switch 2 NRO and matching shader request passed SHA-256 FTP
readback. The final `/switch/` listing contained no ReManga build backups.
The corrected screenshot and active font family await a fresh console run.

## Label fitting and Switch 2 drawable resolution · 1 December 2026

The previous physical Switch 2 run logged a 1280×720 Vulkan surface and
reported that Inter-Regular could not be opened from RomFS. The updated
NRO mounts RomFS during startup and uses libounce's native handheld window
sizing with separate logical and drawable dimensions.

The raster label regression reproduced first-line clipping before the fix at
1×, 1.5× and 3×. It now passes, along with fitted-width checks for multilingual
and multiline text. `ApplicationScaleTests` exercised a 1920×1080 raster at
1280×720 logical points. It drew a 44-point control at 66 pixels and delivered
normalized touch at the same logical coordinates. Navigation, content-scroll
and ReManga model tests passed. The Switch backend passed a syntax check
against first-generation libnx headers.

The Switch 2 Release NRO and shader capture request built with the installed
libounce SDK. Both deployed files in `/switch/` matched their local SHA-256
on FTP readback. The new physical run still needs to confirm the negotiated
drawable extent, the Inter load and the reported labels on the console.

## Top clearance for navigation glass · 1 December 2026

The macOS raster `UIKitNavigationTests` suite passed. It covers the fallback
margin in compact and regular height, the content inset and bar visibility,
and the effect of a reported top safe area. At 1280×720 and scale 1, the
test routed a press to the corner button and checked that the expanding glass
stayed within the top window edge. `ContentScrollViewTests` and the ReManga
model tests also passed. The optional `ScrollEdgeEffectsTests` target requires
a PNG encoder, which was disabled in the local raster Skia build.

The Switch 2 Release NRO and shader capture target built against the
`dkp-pacman` installation under `/opt/devkitpro`. The app used GCC 16.1.0,
libounce 20261127-1 and OunceVK 20261123.1-1. The pinned Horizon Skia archives
were rebuilt with GCC 15.2.0. The ELF contains the navigation change and the
NRO icon, NACP and RomFS asset ranges passed validation. A capture request
for the new shader ABI is staged in `build/switch2/shader-capture/`. The prior
bundle and verification request are retained under `build/switch2-sdk15/`.
FTP readback matched the NRO and matching capture request uploaded to `/switch/`.
Both previous ReManga NRO backups were deleted from that directory, and the
final listing showed no ReManga build backups. The updated bar and shader
capture await runs on the physical console.

## Switch 2 shader capture deployment · 1 December 2026

The Switch 2 Release NRO and `ReManga.switch-shader-capture` target built
with the libounce SDK and Horizon Graphite/Vulkan Skia archives. ReManga
model tests passed. The staged NRO had valid icon, NACP and RomFS asset
ranges. FTP readback matched the local SHA-256 for both `/switch/ReManga.nro`
and `/switch/ReManga.shader-bake`. The previous NRO was preserved at
`/switch/.ReManga.nro.650528a0092a.previous`.

Capture `650528a0092a43db90408025ada37a3a` completed on the Switch 2.
The OunceVK log records all 18 fixture stages, a clean application exit,
and export of a 2,039,758-byte Vulkan cache and 6,300-byte Graphite key
file. The log also reports a RomFS Inter font load warning and a fixture
library rename warning. The importer validated both cache files. The
rebuilt NRO contains both files byte for byte, including 76 Graphite
pipeline keys. The build used thin static archives in the local build
directory to work within the host's available disk space.

FTP readback matched the SHA-256 of the bundled NRO and replay request
`8eb8c134d8bc4b76b84f656d358fd707` in `/switch/`. The capture NRO was preserved
as `/switch/.ReManga.nro.8eb8c134d8bc.previous`. The replay request awaits a
console launch. Replay and performance of the bundled cache remain unmeasured.

## Switch 2 shader baking · 30 November 2026

The Switch 2 Release NRO and capture target built with devkitA64,
libounce and OunceVK. The arm64 iPhone build and ReManga model tests
also passed. A headless macOS raster run used the same offline
fixture and portable symbols. All 18 replay stages completed and rendered
106 frames, including a decoded reader page. That replay exposed a missing
optional symbol lookup, now handled through the existing portable fallback.
The shared backend changes also passed syntax checks with Switch 1 libnx
headers.

Host tests exercised both request modes, one-shot consumption, a stale ABI,
cache envelope integrity, SD replacement, capture import and bundled
verification with simulated device output. The importer rejected malformed
keys, stale run IDs and a mismatched replay count. The capture NRO and
request are staged in `build/switch2/shader-capture/`. The execution
environment denied the FTP connection to the Switch 2, so native OunceVK
cache generation, bundled GPU replay and hitch reduction remain unverified.

## Scroll indicators and Details carousel · 30 November 2026

Offline inspection of iOS 27.2 UIKitCore found separate horizontal and
vertical indicator base insets, per-edge addition of client insets, and an
accessory path that can extend towards the window's bounding path. The Swift
Details reference pins its recommendations collection to the list row itself
and assigns the row's margins beyond the safe area to both horizontal inset
properties. NXKit computes placement in shared C++.

The macOS indicator, content-scroll-view, collection/list/search, and
navigation suites passed. Indicator tests cover a single-sided cutout,
controller safe areas, changes to the window and viewport, explicit insets,
the automatic-adjustment opt-out, and both ends of a nested horizontal
scroll range. ReManga model tests, the arm64 iPhone build, and the Switch 2
NRO build passed. The changed SDK and carousel sources passed arm64 Android
NDK syntax checks. The signed arm64 build was installed through Device Hub
on `iPhone Pro XITRIX` (iPhone 15 Pro Max, iOS 27.2). This installation did
not include a launch or a visual comparison. The window safe-area rectangle
can conservatively retain a clearance when a backend reports symmetric insets.

## Landscape safe areas · 30 November 2026

An independent native reference on iPhone 15 Pro Max (iOS 27.2, 932×430 points)
measured a 59-point side safe area. The navigation container's bar layout
region started 24 points from the top, the navigation bar was 54 points tall,
and the leading glass capsule began 38 points from the edge. The child
reserved 78 points at the top. The bar's ordinary layout margins placed
content 75 points from each side. Offline inspection of UIKitCore showed
that the top-bar center receives its own avoidance area and minimum offset.
SpringBoard's scene layout separately resolves bar alignment and bar size
class. NXKit adopts the separation with its own geometry-based placement
rule. Exact agreement with the private scene policy remains unverified.

UIKit plain-list cells spanned the full 932 points. List-cell `contentView`
started at x=59, and its layout margins started at x=75. A custom collection
cell kept a full-width content view and inherited the horizontal safe area.
The iPhone 18 Pro Simulator on iOS 27.0 showed the older top-aligned UIKit bar.

The macOS navigation, collection/list/search, scroll pocket, content scrolling,
and scroll indicator suites passed, as did the portable ReManga model tests.
The navigation regression exercises asymmetric corners and insets, rectangular
fallback, scroll inset adjustment, and rotation back to portrait. The separate
interactive navigation suite still fails the glass preview width assertion
that also fails at the pinned SDK revision `6fd954e`.

The arm64 iPhone build and Switch 2 NRO build passed. The changed C++ files
passed Android arm64 NDK syntax checks. These checks cover compilation, and
the updated layout still needs visual verification on physical devices.

## Search focus pacing and placeholder · 30 November 2026

The macOS navigation regression verifies that the field requests 120 FPS and
reuses the original placeholder raster at the same scale while the field
narrows. The normal and uncapped frame-pacing tests and the ReManga model
tests passed. The uncapped environment override is internal to the renderer.

Metal presentation timestamps from the display-linked build on an iPhone 15
Pro Max (iOS 27.2) showed 8.3 ms and 16.7 ms intervals during Catalog search
transitions, plus one 25 ms interval. GPU work reached 12–19 ms during parts
of the motion in the sampled run, which reported Serious thermal state.
These measurements preceded shortening focus from 260 ms to 220 ms.
Xcode signed, installed and launched the final build on `iPhone Pro XITRIX`.
The physical-device check opened the native keyboard with the caret before
the placeholder and dismissed search with the glass X.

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

Reference: the native ReManga working tree based on `720f8e9`, including its existing user changes, which were left untouched. That run applied the original source-port patch to SDK base `1e613eb3` from uncommitted trees. The earlier prototype's macOS/physical-iPhone results do not verify this source rewrite.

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

## iOS rotation and layout freshness — 2 December 2026

- `scripts/test.sh` passed. The headless `LayoutPassTests`, `ApplicationScaleTests`, and `UIKitNavigationTests` passed. The new layout regression checks that a margin read during the parent layout sees the current lateral safe-area insets.
- The arm64 iPhoneOS 27.1 SDK build compiled and linked ReManga with an iOS 15 deployment target, including the SDL keyboard changes and Metal geometry path. The default Xcode build could not write to its DerivedData location. The Ninja validation build used a freshly built Graphite archive without the optional JPEG and PNG codecs.
- The updated native rotation and concentric-corner fixtures passed SDK syntax checks. CoreSimulator and CoreDevice services were inaccessible, so the iOS app and its UI tests could not run. Keyboard-visible rotation, landscape-to-portrait resume, visual rotation pacing, and matched native screenshots still need runtime verification.
- Both patches apply and reverse cleanly against the pinned NXKit and SDL source. The build helper is idempotent.

### Display-timed iOS rotation follow-up — 2 December 2026

- The arm64 iPhoneOS 27.1 validation target compiled and linked. It uses the same Graphite validation archive and iOS 15 deployment target.
- The model, application-scale, navigation, and layout tests passed. The layout regression samples one eased transition at 60 and 120 Hz, skips a tick in each run, and checks the rendered child geometry against the current window size and safe-area insets. It also checks reversal and background settlement.
- The native fixture and its XCTest source passed Simulator SDK syntax checks. Actual frame presentation times, the end-to-end keyboard and resume paths, and rotation smoothness on a physical display remain unmeasured. This session could not connect to CoreSimulator.

### Details presentation trace on iPhone — 2 December 2026

The supplied recording has 445 video frames over 7.735 seconds. Four rotations show the system transform advancing between visible changes in cover crop, text wrapping and control positions. The video frames establish the symptom. The presentation counts below come from Metal's host-time callbacks.

The arm64 RelWithDebInfo diagnostic build ran on an iPhone 15 Pro Max, iOS 27.3 (24C5058a), at 430 × 932 points and 3× scale on a 120 Hz display with Low Power Mode off. A development replay opened the top of Details for “Система всемогущего дизайнера” and requested eight alternating orientations through the native window scene. Each UIKit transition lasted 300 ms. The attribution run verified that the cover image had loaded. The validation Skia build used WebP decoding and omitted the optional JPEG and PNG decoders.

| Within the 300 ms animation windows | Baseline | Ancestor safe areas refreshed before nested layout |
| --- | ---: | ---: |
| Display callbacks | 172 | 181 |
| Skipped while the previous Metal buffer was in flight | 129 | 130 |
| Drawables acquired at the requested dimensions | 43 of 43 | 51 of 51 |
| Intermediate layouts presented before the animation ended | 35 total, 4–6 per rotation | 42 total, 5–7 per rotation |
| Median / maximum time between those presentations | 58.35 / 66.68 ms | 50.01 / 66.68 ms |
| Median / maximum CPU frame time | 27.04 / 44.85 ms | 21.52 / 42.62 ms |
| Median / maximum layout and display-update time | 21.39 / 34.84 ms | 15.63 / 27.94 ms |
| Median / maximum time spent configuring and fitting cells | 14.43 / 22.22 ms | 9.74 / 17.16 ms |
| Median / maximum time in `nextDrawable` | 1.23 / 1.93 ms | 1.23 / 6.51 ms |
| Median / maximum Graphite command-buffer GPU time | 23.70 / 28.97 ms | 23.71 / 28.86 ms |

Baseline callbacks had a median 9.22 ms until the requested presentation. The median CPU recording and submission phases took 3.04 ms and 1.15 ms respectively. The longest gap between delivered callback targets was 44.51 ms. No callback took the elapsed-target exit, and no acquisition returned nil or mismatched dimensions. A separate attribution run on the original layout measured 10.47 ms median GPU time, so GPU time varied between runs. Its geometry trace showed 22 fitting calls per rendered sample when widening and 33 when narrowing. The first pass used the previous sample's lateral safe area. Refreshing the ancestor chain brought those counts to 11 and 22. The second narrowing pass followed a change in the automatic horizontal content inset after rebuilding content size.

The ancestor fix improves layout time and presentation count in the paired runs. The remaining stalls still prevent smooth live reflow. An additional run using Graphite's raster-path diagnostic control had a 25.04 ms GPU median and 4–5 presentations per rotation. It did not improve the pacing. Core layout regression coverage exercises the first synchronous child layout under two intermediate hosts and requires the new viewport and safe area to arrive together. The old code fails that check. The device replay did not exercise the keyboard or background-resume scenarios and there was no matched Swift footage.

`scripts/test.sh`, `LayoutPassTests`, `ApplicationScaleTests` and `UIKitNavigationTests` passed. Both `scripts/build.sh ios` and the arm64 RelWithDebInfo Ninja build linked against the iPhoneOS 27.1 SDK with the iOS 15 deployment target. The signed Ninja build installed and launched on the same phone with the replay removed and diagnostics disabled by default.

### Stable drawable and live reflow on iPhone — 2 December 2026

The follow-up used the same iPhone 15 Pro Max, iOS 27.3, the same Details title, and eight alternating 300 ms rotations. A separate Metal stage-counter run captured 29 transition frames. A representative frame at 2258 × 1828 had 92 render passes, including drawable-sized MSAA reloads and offscreen gradient, blur and glass passes. A trial that overlapped frames while resizing the drawable on each tick acquired 102 drawables, of which 89 had zero presentation timestamps. The fixed pool kept one 1108 × 1108 backing extent while NXKit measured and drew new logical viewport sizes.

| Within the 300 ms animation windows | Earlier ancestor-layout fix | Stable backing and overlapping layout |
| --- | ---: | ---: |
| Distinct intermediate layouts presented before the animation ended | 42 total, 5–7 per rotation | 95 total, 11–14 per rotation |
| Median / maximum gap between presentations | 50.01 / 66.68 ms | 16.67 / 33.34 ms |
| Median layout and display-update time | 15.63 ms | 10.42 ms |
| Median / maximum time in `nextDrawable` | 1.23 / 6.51 ms | 0.01 / 1.24 ms |
| Median Graphite command-buffer GPU time | 23.71 ms | 17.92 ms |
| Collection fitting calls per rendered sample | 11 widening, 22 narrowing | 11 in both directions |

All 107 acquired rotation drawables matched the requested extent. The eight zero-time presents were endpoint samples. The renderer restores a native-density backing when the transition settles. Stage counters ran separately from the pacing measurement. Shader caches were left warm as part of the ordinary replay.

Catalog Search showed the native 430 × 347-point keyboard before rotating and the 932 × 224-point keyboard in landscape. The replay exercised landscape, portrait and landscape with Search focused. Opening Settings sent ReManga to the background at 932 × 430 points. Bringing the same app process back refreshed NXKit to the native 430 × 932 portrait window with 59-point top and 34-point bottom safe areas. The device verification used UIKit scene geometry requests and app lifecycle logs after the XCTest runner timed out enabling automation.

`scripts/build.sh ios`, `scripts/test.sh`, and the focused collection, layout, application-scale and navigation suites passed. The native reference fixture and its XCTest bundle built with the iPhone Simulator SDK. The signed build installed and launched on the paired iPhone with the temporary replay removed. There is no matched Swift footage for this run.

### iPhone image decoding — 2 December 2026

The validation Skia build had WebP enabled and optional JPEG and PNG codecs disabled. With the ImageIO fallback, the physical iPhone decoded `switch-icon.jpg` at 256 × 256 and `icons/NoUserAvatar.png` at 114 × 114 through the same `UIImage` path that downloaded artwork uses.

### iPhone post-rotation collection scrolling — 2 December 2026

On the iPhone 15 Pro Max running iOS 27.3, the replay started a scroll through
SDL gestures just after each native rotation completed, then repeated the drag
about three seconds later. Details used “Система всемогущего дизайнера”.
Baseline and updated runs started from the same content offsets for each
screen and orientation. The first 300 ms window below counts actual Metal
presentation timestamps. CPU layout of Details was below 0.2 ms at the 95th
percentile in the baseline. The display link reported an 8.34 ms interval,
while acquiring a drawable could block the main thread for 15 ms.

| First 300 ms | Presented frames before → after | Median gap before → after | Drawable acquisition p95 before → after |
| --- | ---: | ---: | ---: |
| Details, landscape | 22 → 28 | 16.67 → 8.34 ms | 15.05 → <0.02 ms |
| Details, portrait | 23 → 33 | 12.50 → 8.34 ms | 14.86 → <0.02 ms |
| Catalog, landscape | 16 → 26 | 16.67 → 8.34 ms | 12.98 → 0.04 ms |
| Catalog, portrait | 21 → 32 | 16.67 → 8.34 ms | 13.26 → 0.03 ms |

Landscape Details still had 12.50 ms p95 presentation gaps in the first
300 ms and a 9.36 ms median Graphite GPU time. Extending drawable-driven
pacing to all scrolling reduced fully settled landscape throughput, so the
change is limited to the first active interval after rotation. Keeping the
regular link at maximum refresh alone did not reproduce the improvement.

Details kept 13 intermediate presentations per normal rotation, compared
with 13 and 12 on the baseline. The return rotation started during an
active drag in a separate run and presented 14 intermediate layouts.
UIKit scene geometry requests and SDL gesture replay exercised the actual
renderer on the phone. Physical finger timing and matched Swift-reference
footage were outside this replay.

The ReManga model tests and the focused frame-pacing, collection/search,
application-scale and layout suites passed. `scripts/build.sh ios` built the
arm64 app with the iPhoneOS 27.1 SDK. The signed build without the replay
hooks installed and launched normally on the same iPhone.

### ReManga dependency checkout — 2 December 2026

The ReManga model tests and `scripts/build.sh ios` passed after removing the
consumer patch files and build hooks. The build used the clean local NXKit
commit `5c2f59e`, which includes the iOS ImageIO fallback and inherits the
rotation and scrolling changes from `715b2c6`. NXKit selects SDL commit
`110b3d6a2e` through its own submodule.


### Shared UIKit controls — 2 December 2026

Native development fixtures on iOS 27.3 and the iOS 27.1 public SDK headers
established the search, segmented, and activity control measurements.
The NXKit Metal gallery ran on the same simulated iPhone 18 Pro at 3× in
light and dark appearance. Routed SDL touches cleared populated search text
and selected a segment. Framebuffer samples showed movement in the three
running indicators and zero changed pixels in the stopped one.

`scripts/build.sh ios`, `scripts/build.sh simulator`, and `scripts/test.sh`
passed. The ReManga simulator capture opened Catalog search with the OS
keyboard visible. The verification covered portable API and geometry and
the NXKit visual treatment. This pass did not run on a physical iPhone.

The five focused macOS suites passed, covering activity, segmented control,
search and collection, navigation, and label configuration. The Switch 2
UIKit library cross-built. The additional interactive-navigation suite
requires PNG encoding absent from the host raster Skia archive.

### Activity indicator visual correction — 2 December 2026

Compared the original iOS 27.3 UIKit capture with the previous NXKit ring
and the revised radial drawing at the same 3× scale. The revised Metal
gallery rendered in light and dark. Two successive light samples showed
opacity changes on the running indicators and zero changed pixels on the
visible stopped one. The new raster regression checks clear space between
each spoke and a transparent center. The focused activity tests, ReManga
model tests and iPhone build passed.

### Aligned control state captures — 2 December 2026

Compared 82 iOS 27.3 Simulator states at 3×. Search has 20 comparisons across
ten states and two appearances. Segmented controls have 16 resting comparisons
and six XCTest hold, drag and release comparisons. Activity indicators have
40 comparisons across five styles, four running or stopped states, and two
appearances. All ten hidden indicators had exactly matching empty frames when
captured through the same simulator screenshot path. The sampled light medium
and large blade widths matched UIKit at both body positions. Active animation
and focused caret screenshots were captured independently.

The CSV records any RGB channel delta and the normalized RGB mean absolute
error for each capture pair. Every visible comparison exceeds the requested
0.1% threshold. For the measurement regions and appearance differences see
[NXKit's component notes](../ThirdParty/NXKit/docs/controls/components.md).

The final iOS and Simulator builds, ReManga model tests, and five focused
host suites passed.

### Physical iPhone install of the revised controls — 2 December 2026

The signed arm64 ReManga build from `scripts/build.sh ios` installed and
launched on the paired iPhone 15 Pro Max, iPhone Pro XITRIX. This check covered
installation and a normal app launch. On-device visual assessment is pending.

### Cancel centering and segmented drag — 2 December 2026

The arm64 iPhoneOS 27.1 build succeeded with DerivedData in the workspace.
The signed bundle installed and launched on iPhone Pro XITRIX. ReManga model
tests and focused navigation, search and segmented tests passed. The
Simulator app opened Catalog Search with the keyboard and displayed the
segmented control on manga Details. The comparison replay covered a hold,
movement inside the starting segment, a cross-segment drag and release in
light and dark appearance. The focused host test also exercised cancellation and the
absence of a resting lens border. Physical finger interaction remains for
on-device testing.

The Cancel test measured 0.190 points of center error before the correction
and less than 0.00001 points afterward during the same off-center drag.
In both appearances the segmented lens followed a 25-point drag inside a
single segment, matching the displacement in the native fixture. The 16
resting and eight interaction comparisons of the segmented control yielded
0.628% to 2.366% normalized RGB error across the aligned crops.
The 20 SearchBar comparisons yielded 0.545% to 8.063%. No comparison of
these two controls met the 0.1% threshold. The activity indicator rows in the
combined report come from the earlier captures of the same implementation.

### Resting SearchBar Cancel — 2 December 2026

The iPhone screenshots show a 48-pixel trailing inset and a 43 × 43 pixel
glyph in NXKit, against 60 pixels and 51 × 51 in UIKit. The native
iOS 27.3 fixture measured 16-point margins at 390 and 402 points and
20-point margins at 440 points. The updated Catalog Simulator captures
agreed on the inset and glyph extents at 402 and 440 points. The ink
center retained a one-pixel horizontal difference. Normalized mean RGB
error over the dark Cancel button crop was 1.352% and 1.367%, respectively.
The iPhone and Simulator builds, focused navigation and search tests, and
model tests passed. The signed build installed and launched on iPhone Pro
XITRIX. The post-fix pixel measurements are from the Simulator captures.

### Raised Details selection and outside tracking — 2 December 2026

The iOS 27.3 fixture measured 97 × 28 points at rest and 121 × 44
points during a hold on the middle segment. Five touch replays moved above,
below, and beyond both ends of the control and back into the row. Each
UIKit replay committed one selection on release. The native lens showed
about 9–10 points of elastic overshoot at the ends. NXKit clamps its model
position at the end segment centers.

A routed host regression in a vertically scrollable view verifies the
expanded size, continuous outside movement, release, cancellation, and a
disabled destination. The navigation, collection/search, and model suites
passed. The Simulator and iPhone builds passed. The signed iPhone build
installed and launched on iPhone Pro XITRIX.

### Horizontal-only segmented lens lift — 2 December 2026

Six iPhone 18 Pro Simulator gesture replays exercised a tap, two fast
horizontal drags, a vertical swipe, and horizontal and vertical drags after
a 250 ms stationary hold. The tap selected once and retained the resting
size. Both vertical gestures scrolled without changing lens size or
selection, including after responder admission. The lens began lifting
only when the horizontal recognizer claimed the drag. All three horizontal
drags selected once at release.

Six focused host suites, ReManga model tests, and iPhone and Simulator builds
passed. The signed build installed and launched on iPhone Pro XITRIX. The
gesture measurements came from the Simulator fixture.

The NXKit Simulator fixture replayed the same five gestures as UIKit and
committed the same segment once per release. The held middle lens frame
was 121 × 44 points on both implementations.

### Segmented title masking — 2 December 2026

The matched iPhone 18 Pro Simulator fixture held the moving lens across
the end of a word. The shared TabBar mask preserved regular ink outside
the aperture and selected ink refracted along both edges. In the fixed
left glyph-edge crop, normalized mean RGB error against UIKit fell from
11.0% to 7.6%. The focused raster regression independently checks both
ink variants in the same title and checks edge refraction at constant lens
geometry. The segmented, navigation, collection/search and TabBar suites
passed. The Simulator and iPhone builds passed. The signed masking build
installed and launched on iPhone Pro XITRIX.

### Segmented lens response — 2 December 2026

The iPhone 18 Pro Simulator replay used a vertically scrollable host with
default touch delays. Time from raw app contact to the first sampled
horizontal lens movement was 375 → 22 ms for a tap, 188 → 40 ms for a
120 ms drag, and 164 → 47 ms for a 240 ms drag. In the 240 ms drag the
first horizontal sample moved 59.3 → 10.7 points. Each gesture selected
once on release. The final vertical swipe scrolled without selecting and
had a brief 3.4-point partial lift, versus no lift in the native fixture.
There was one replay per condition. The measurements are presentation-layer
samples and do not measure physical touch-to-photon timing.

The segmented, LensView, switch, TabBar, control arbitration and scroll
content touch suites passed, as did ReManga model tests. The standalone
SliderTests target could not link the PNG capture helper against the host
Skia archive. Simulator and arm64 iPhone builds passed. The signed build
installed and launched on iPhone Pro XITRIX.

### Segmented hold and tap travel — 2 December 2026

The iPhone 18 Pro Simulator fixture replayed a quick vertical swipe, a
stationary hold followed by vertical motion, a horizontal drag and taps on
the current and another segment. The quick swipe scrolled with the lens
flat. The hold took ownership at the 180 ms threshold, with the lift first
sampled at 188 ms, and the following vertical motion did not scroll. A tap
on the current segment stayed flat. The repeated tap on another segment
rose from 28 to 43.6 points during travel, landed near 620 ms after release,
and emitted one selection change.

Six focused host suites, ReManga model tests, and iPhone and Simulator builds
passed. The signed iPhone build installed and launched on iPhone Pro XITRIX.

### Segmented lens travel on gesture recognition — 2 December 2026

The iPhone 18 Pro Simulator fixture replayed a hold on a different segment,
a horizontal drag that reversed during the approach, and a drag that
started inside the lens. The lens center stayed at 150.5 points across
recognition in all three runs. Later samples showed the lens rising from
28 to 44 points as it moved. The reversing drag followed the new target.
The inside drag preserved its 8.5-point grab offset. All three gestures
committed once on release and returned to the 28-point resting height.
These measurements describe the presentation layer.

Six focused NXKit suites and ReManga model tests passed. The iPhone and
Simulator builds succeeded. The signed build installed and launched on
iPhone Pro XITRIX. Gesture verification was performed in Simulator.

### Resting segmented lens color — 2 December 2026

The iOS 27.3 iPhone 18 Pro Simulator fixture identified the resting lens
layer's default `_controlForegroundColor` with the selected tint unset.
The layer resolved to opaque white in light appearance and `#EBEBF5`
at 30% opacity in dark appearance, or 38% with Increase Contrast.
Screenshots over black, white, and a colored backdrop confirmed that the
visible dark selection reflected the background.

The segmented, trait collection and LensView host suites passed. They
covered trait resolution, same-bounds contrast changes, rendered background
compositing, and setting and clearing a custom tint. ReManga model tests
passed and the arm64 iPhone build linked. The updated ReManga color was
tested in the host raster fixture. The canonical SDK color smoke test and
the ReManga SDK's macOS backend syntax check passed. The full macOS build
requires the missing Graphite/Metal Skia archive.

On 3 December 2026 the signed build containing the new color installed
and launched on iPhone Pro XITRIX. This confirms deployment and launch.

### Glass menu self-reflection and iPhone install · 3 December 2026

A native UIKit probe and the updated NXKit Demo ran on the same iPhone 17 Pro
simulator with iOS 27.0 build `24A434`. The UIKit layer capture showed blur
followed by foreground displacement during presentation and dismissal.
The submodule's glass-container, navigation and button suites passed on
macOS. The glass-container raster test checks color reflection near the
shoulder at 1×, 2× and 3× and verifies the unchanged center and panel clip.

Xcode compiled and signed the arm64 ReManga build with the reflection pass.
DeviceCtl installed it on iPhone Pro XITRIX and listed
`ru.xitrix.remanga.nxkit` at 0.1.0, build 1. The iPhone check verifies
installation. The visual comparison used Simulator.

### Glass menu opening timing and join · 3 December 2026

Compared the updated sample with native UIKit on the iPhone 17 Pro Simulator,
iOS 27.0 build `24A434`. The updated foreground retains soft edges while
the rows are readable. The submodule's Glass-container suite verifies that
increased pair spacing bridges a wider gap while the adjacent capsule
stays independent. Button and navigation tests passed. The slide-clock
assertion in the navigation suite passed when rerun after the Simulator
capture. This verification used Simulator and macOS tests.

### Glass menu lensing and pre-change device install · 3 December 2026

Installed the current signed ReManga checkout before editing the menu lens on
iPhone Pro XITRIX (iPhone 15 Pro Max). Xcode verified the installed bundle
`ru.xitrix.remanga.nxkit`, version 0.1.0, build 1.

Measured the native menu's optical presentation layers on the iPhone 17 Pro
Simulator using iOS 27.0 build `24A434`. The updated macOS glass-container,
button, and navigation tests passed. The raster fixture checks that the
displaced foreground does not leave detached copies at 1×, 2×, or 3×.

The updated simulator build passed the shared-platter UI test. A second
recording captured the complete middle-menu opening and closing and was
compared frame by frame with the native menu on the same runtime.

### Shared-platter menu collapse and Glass fade

Compared the shared middle menu on the iPhone 17 Pro simulator, iOS 27.0
build `24A434`. At approximately 98 points high, the returning silhouette
was 83 points wide in UIKit, 75 in the previous port, and 89 in the updated
port. The late fade retains the platter's material through the overlap.
The iOS shared-platter UI test and the three macOS suites passed, including
the new direct and batched Glass overlap checks.

### Menu closing pace and navigation foreground

Compared the shared middle menu on the iPhone 17 Pro simulator, iOS 27.0
build `24A434`, with recordings aligned at early closing motion. The
returning silhouette reached 98 points high after about 152 ms in UIKit,
132 ms in the previous port, and 147 ms in the updated port. The macOS
suites and both navigation-grouping simulator tests passed. The raster
fixture checks glyph width, clipping, blur, and the restored foreground.

### Navigation glass rim during menu reconnection

The shared-platter capture on the iPhone 17 Pro simulator, iOS 27.0 build
`24A434`, shows the top rim returning while the navigation symbols
are still fading in. The shared-platter UI test and the three macOS suites
passed. The raster regression verifies that foreground opacity leaves
the underlying glass and rim pixels unchanged.

### Rounded navigation glass cap

Compared the shared menu closing frames on the iPhone 17 Pro simulator
with iOS 27.0 build `24A434`. The updated cap has rounded corners at
its live width. The simulator UI test and the macOS glass-container,
button, and navigation tests passed. The cap raster test compares the
transient geometry with a capsule created at the same width, both alone
and joined to a second glass surface.

### Updated menu build on iPhone · 3 December 2026

Built and signed ReManga 0.1.0 (build 1) from the current NXKit submodule
working tree using the iPhoneOS 27.1 SDK. Installed the arm64 build on
iPhone Pro XITRIX (iPhone 15 Pro Max). CoreDevice confirmed install
sequence 4268 and listed `ru.xitrix.remanga.nxkit` on the device.
The build includes the menu timing, foreground lensing, shared glass
rim, symbol crop and blur, and rounded carrier cap changes.
