# Source-port verification · 16 November 2026

## Picture in Picture avoidance update on iPhone · 9 December 2026

ReManga built against upstream NXKit `8f74d18` with the overlay avoidance
changes applied locally. Its iOS binary contains the window aggregation,
tab controller contribution and native bridge. The arm64 iPhoneOS build used
the iOS 27.1 SDK and runtime Metal shaders. ReManga's model tests passed.
The NXKit Core, navigation, and tab controller raster suites passed on
the updated submodule.

CoreDevice installed the update in place over USB as
`ru.xitrix.remanga.nxkit` on iPhone Pro XITRIX (iPhone 15 Pro Max, iOS 27.3
build `24C5058a`). The phone listed ReManga 0.1.0 (build 1) and accepted a
foreground launch. A separate native fixture on the same device verified
the PiP movement and restoration. The ReManga install check covered launch.

## Manga Details scrolling on iPhone · 8 December 2026

XCTest replayed the same five drags in Solo Leveling Details on iPhone 15
Pro Max, iOS 27.3 (`24C5058a`), at 430 × 932 points and 3× scale. The phone
reported 120 Hz maximum and Low Power Mode off. The baseline and initial
reduced-intermediate run were nominal. The final installed build replay
was at fair thermal state. Rates use `MTLDrawable.presentedTime` across
the measured active drag windows. GPU times use Metal completion timestamps.

| Metric | Baseline | Reduced intermediate | Final build |
| --- | ---: | ---: | ---: |
| Presented frames per second | 96.1 | 114.3 | 115.9 |
| Presentation interval, p95 | 16.67 ms | 8.34 ms | 8.34 ms |
| Intervals of 12 ms or longer | 159 | 37 | 27 |
| GPU duration, p95 | 13.86 ms | 10.32 ms | 9.95 ms |
| Layout duration, p95 | 0.52 ms | 0.51 ms | 0.56 ms |

Metal counters sampled five frames in each build. The baseline drew the
radial gradients into two intermediates that reached 1536 × 3072 pixels.
Those passes disappeared after the optimization. The remaining longest
sampled passes used the 1290 × 2796 device target and included several
compositing operations. The Chapters pane averaged 113.3 fps across five
drags, including one 120 fps drag.

A deterministic raster comparison of the old and new gradient paths at
three body heights and 1× and 3× scale had a maximum difference of two
8-bit channel values. App screenshots confirm the same content and scroll
positions. The model tests and both the iPhoneOS and iOS Simulator builds
passed. CoreDevice installed the final build and confirmed a normal launch
after the replay. Traces and the raster fixture are under
`build/details-scroll-review/`.

## iPhone installation · 8 December 2026

The current arm64 iPhoneOS build passed strict signature verification and
was installed as `ru.xitrix.remanga.nxkit` on iPhone Pro XITRIX (iPhone 15
Pro Max, iOS 27.3 build `24C5058a`). CoreDevice confirmed launch. This
device pass covered installation and launch.

## TV focus appearance · 8 December 2026

The 1920 × 1080 dark raster replay was compared with the native Apple TV 4K
tvOS 27.0 simulator captures at the matching focus destinations. Focused
NXKit cards lift above adjacent layers, while focused buttons and menu rows
show a light face with dark ink. The tab focus face uses the existing bottom
glass lens. Artwork rim lighting, control corner shapes, and typography still
differ from the native captures.

A pixel regression verifies that a lifted card covers an overlapping later
sibling with its own z position and restores the ordinary order when focus
leaves. The replay checks the neutral focus fill for buttons and menu rows
and verifies that it reappears when focus returns to the selected tab. The
tab, button, segmented-control, navigation, collection, press lifecycle,
scroll physics, and ReManga model suites passed.

A short Apple Metal navigation replay captured raw shaders for the final
renderer ABI. The Apple catalog preserves its earlier content-addressed
sources and adds the verified states from that replay. The iOS Simulator
build passed, and its signed bundle contains 307 Metal libraries with the
matching ABI.

The Switch 2 Release NRO is 46,323,555 bytes with SHA-256
`b7337a337f9ed582fe2c1a6e0e6b8904dea7ee335fd2809d9c095d6137cead91`.
FTP installed the build at `/switch/ReManga.nro`. A readback of that path
matched the byte count and SHA-256. Physical controller testing is pending.

## Details controller scrolling · 8 December 2026

The collection replay holds Down across passive rows while the next
eligible cell starts outside the prefetch range. It verifies intermediate
content offsets, focus handoff to the newly mounted cell, continued scroll
to the bottom after another press, reversal, and release. Details selects
this same natural tracking mode. The collection, tab, press lifecycle,
scroll physics, and ReManga model suites passed.

`DEVKITPRO=/opt/devkitpro scripts/build.sh switch2` produced the Release NRO
with `UIKIT_BUILD_NXKIT=OFF`. The artifact is 46,311,267 bytes with SHA-256
`3219f8bd06ef97c60327cb70f270e2a7d798ad84a78336bc1494851a325bf2fa`.
FTP installed the build at `/switch/ReManga.nro`. A readback of that path
matched the byte count and SHA-256 above. Physical controller verification
is pending.

## Collection focus lift and bar entry · 8 December 2026

The TV-idiom raster test verified a focused card draws past its resting
frame, retains its cell and content frames, and returns to its original
appearance when focus leaves. The directed-input replay exercised entry to
the selected tab from above a different tab, Up from either side with both
navigation item groups, Up from the opposite side to trailing-only items,
and traversal past a disabled navigation item. L and R selected the new
tab's content from both the bar and its content region. An empty destination
left no item focused.

The tab, navigation, collection, press lifecycle, scroll physics, and ReManga
model suites passed. The Switch 2 Release NRO built and was uploaded to
`/switch/ReManga.nro`. FTP readback verified its 46,307,171 bytes and SHA-256
`2bda65688b18acbe4d3175e5f1b315f885ee09730c9e5051f82891a8f8e11855`.
Console interaction has yet to be verified.

## Switch 2 focus follow-up · 8 December 2026

The 1920 × 1080 Switch recording (Album capture `2026120813523700`,
29.9 seconds) shows the Details screen clipping full-width rows when
focus enlarges them, stopping on description and tag rows, and changing
scroll offset abruptly. The restored UI uses the original bottom Liquid
Glass bar and fixed collection geometry. Only selectable chapter rows and
embedded controls participate in Details focus.

The host replay checks focus moving past read-only rows and among tag
buttons, Confirm activating the intended tag, continued movement below the
row, and unchanged cell frames and content size. It also checks an
intermediate scroll sample, layout retaining that sample, D-pad release,
rapid retargeting, and cancellation of the superseded timer. The UIKit
tab, navigation, button, collection, press lifecycle, scroll physics, and
ReManga model suites passed.

The corrected Switch 2 Release NRO is 46,298,979 bytes with SHA-256
`0ceb7aea226a555990c4eb651bce6ab2f906d1e983e9634a0d069cdc87e7e523`.
FTP readback verified that digest at the installed path, `/switch/ReManga.nro`.
Console interaction with the replacement build still needs a walkthrough.

## tvOS focus comparison · 8 December 2026

The native UIKit reference ran on a tvOS 27.0 Apple TV 4K simulator at
1920 × 1080 in dark appearance. XCTest drove the Siri Remote through 17
settled capture points. The route covered focus-driven tab selection,
Down and Confirm entry, return to the tabs, lateral and vertical grid
movement, movement to a menu source, skipping a disabled row, opening a
side submenu, and returning to its parent row and grid.

The NXKit raster replay drove the corresponding SDL gamepad events at the
same dimensions and produced the same focus destinations with one visible
difference on dismissal. The native accessibility snapshot had no focused
view immediately after the main menu closed. NXKit visibly restored the
source. The next Down press reached the same grid cell on both. The native
focused image measured 361.1 × 158.0 points in a 320 × 140 cell. NXKit uses
a 1.13 scale for a 361.6 × 158.2-point focused surface. The captures also
show matching focus affordances with differences in rim lighting, blur,
and typography. Native controller motion parallax and transition timing
were outside the settled comparison.

The NXKit replay checked that L/R skip disabled tabs, honor delegate veto,
and restore the last focused grid item. The UIKit tab, navigation, button,
collection, press lifecycle, scroll physics, and ReManga model suites passed.

The Switch 2 Release build linked only the UIKit component kit and uploaded
successfully. FTP readback verified the staged NRO before replacing
`/switch/ReManga.nro`. It is 46,311,267 bytes with SHA-256
`3ea14709b2a2dca89de53fd522ab93e696d54e28beb75773b3c9c7c1646cd912`.
Console launch and a physical controller walkthrough remain unverified.

## Directional gamepad focus · 8 December 2026

The native reference is UIKit's Apple TV focus model. Apple documents
directional movement between visible eligible items, separate focus and
selection, a collection delegate's focus eligibility, and restoration
when returning to a container. A small fixture type-checked against the
tvOS 27.0 Simulator SDK. There was no installed tvOS runtime for a
native interaction capture.
[Apple TV focus](https://developer.apple.com/documentation/UIKit/about-focus-interactions-for-apple-tv)
[Collection restoration](https://developer.apple.com/documentation/uikit/uicollectionview/rememberslastfocusedindexpath)

Host tests exercised SDL gamepad events, single activation, cancellation
when focus moves with Confirm held, manually positioned grid columns,
hidden and ineligible targets, scrolling to virtualized rows, delegate
veto, restoration after reload, and focus returning to the presenter
after a modal dismissal. The navigation, tab, scroll physics, press
lifecycle, collection and ReManga model suites passed. The Switch 2
Release build passed and the staged FTP readback matched before replacing
`/switch/ReManga.nro`. The updated NRO is 46,286,691 bytes with SHA-256
`e162445a6b06ed3b5feeaa0a2431174ef9fe4ed8b25a06f3f4415a2cc9c1fa95`.
A controller walkthrough on physical hardware is still pending.

The iOS 27.3 Simulator passed the Catalog and navigation touch replays,
including Sort, Filters, tab changes, Details and the interactive back
gesture. The signed Simulator bundle retained its precompiled Metal
catalog and both replays recorded zero Metal source compilations.

## Switch 2 Release build · 8 December 2026

The devkitA64 and libounce build produced a 46,241,635-byte NRO.
The ReManga model tests passed. FTP readback verified the staged
file's SHA-256 before it replaced `/switch/ReManga.nro`.
The deployed digest is
`f03beb2785eaa127a15476a20e5063d8868baa7cc82ca560ff09661782ceec62`.
The renderer uses its runtime shader path because the local seed store
has no cache for this ABI. Console launch and gameplay remain unverified.

## Simulator interaction pacing · 8 December 2026

XCTest replayed touches against the signed ReManga Simulator build on
the iPhone 18 Pro Max profile, iOS 27.3 (`24C5049d`), at 440 × 956 points
and 3× scale. The replay covered Catalog in both directions and at the
edge, Sort and Filters, History and Downloads pulls, Profile, Details and
its interactive back gesture, Search with the software keyboard, chapter
scrolling and toolbar toggling, and Reader Comments expansion, list
scrolling, and collapse while pages arrived. Checkpoints were captured
from the app. Signed-in Bookmarks was outside this Simulator run.

The initial unbundled trace spent 257 and 204 ms in Metal submission
during the first Catalog drag and 737 ms opening Sort. The matching
offline catalog removed runtime source compilation in the Catalog replay.
The final replay's first drag peaked at 4.90 ms on the CPU, and opening
Sort peaked at 13.78 ms. All four regular Catalog swipes submitted at
about 60 fps. The edge pull had intermittent idle ticks.
The earlier Comments replay spent up to 448 ms in submission when the
first detent expansion needed two additional shader variants. The retained
catalog includes them. Simulator Metal still builds driver pipeline states
as it encounters them. Reusing compiled SkSL and preparing CoreText fallback
reduced the worst first-open Details CPU sample from 85 to 31 ms in the
before and final replays. The final Details scroll and interactive pop
submitted at about 60 fps, with p95 CPU work at 4.38 and 3.69 ms.

Reader Comments preserves mounted cells while fitting up to two appended
rows per batch. Its down and up scroll windows measured p95 CPU work at
4.11 and 4.05 ms and p95 GPU work at 5.13 and 5.28 ms. Their submission
rates were 57.4 and 60.0 fps. Both detent drags submitted at about 60 fps
in their active windows. The longest CPU frame across the four complete
actions was 14.97 ms during collapse, down from 20.60 ms in the preceding
three-row replay.

The Simulator reports a 60 Hz display. The submission rate is derived from
frames sent to Metal during active gesture windows. The CPU and GPU samples
measure the separate workloads against the 8.33 ms frame budget. Some
Catalog and Reader swipes still produced 33 ms submission gaps. Several
of these gaps contain a scheduled render tick with no dirty layers, while
the first Details open and first History transition have measurable work
above the budget. Actual 120 Hz presentation and the signed-in Bookmarks
path remain unverified in this pass.

The Simulator build, ReManga model tests, and focused UIKitCore collection,
runtime effect, corner rendering, and native glass blur raster tests passed.
Traces, test results, and screen checkpoints are under
`build/simulator-smooth/`.

The updated iPhoneOS build passed signature verification and installed
on iPhone Pro XITRIX (iPhone 15 Pro Max) at CoreDevice sequence 6340.
CoreDevice confirmed a regular launch with diagnostic flags cleared.
This iPhone pass verified installation and launch.

## Live bookmark blur · 7 December 2026

REA inspected UIKitCore and QuartzCore from the arm64 iOS 27.3 Simulator
runtime (`24C5049d`). UIKit routes visual effects through backdrop layers
and resolves per-filter scale hints through capture groups. QuartzCore
captures bounded regions of the composited scene, expands them for filter
support, and performs downsampling and GPU filtering. Static inspection
establishes those paths and default settings. QuartzCore can also reuse a
group capture when its renderer keys match, downsample on the active Metal
tile encoder, and filter the affected region with separable SIMD passes.
A small residual kernel has a fused path. The exact branch selected by
the physical device was outside the native trace. Local evidence and
disassembly are indexed in [the REA analysis](../build/live-blur-rea/README.md).

NXKit now renders compatible collection subtrees into a reduced-resolution
target alongside the main one, in painter order. Each blur samples the
current pixels from the smaller target. The tests exercise moving
unrelated views behind a blur, overlapping blur layers, foreground
sharpness, corner clipping and content-mask fallback.

On the iPhone 15 Pro Max, the same signed-in Bookmarks grid averaged
81.7 fps across five 375-point drags at 360 points per second. The
original live-blur control at nominal thermal state averaged 57.7 fps.
Median GPU command-buffer time fell from 18.86 to 9.98 ms. The final
median and p95 presentation intervals were 8.34 and 16.67 ms,
respectively. The final trace recorded 5,610 grouped live blur draws
across the session. The measured drag windows fell short of sustained
120 fps.

Five matched badge crops from the 360-pixel-high before and after
captures differed by 0.45–0.94 on average per RGB channel on a 0–255
scale. The full-screen pass counters on an intermediate grouped build
sampled nine drawable-sized passes per moving frame. The original trace
sampled 19–22. Coverage antialiasing and the single-pass weighted shader
were slower controls and were removed from the final path.

The model tests, corner rendering, layer mask, collection/search, and
iPhoneOS and Simulator builds passed. CoreDevice install sequence 5988
installed the measured version. The regular launch used its new bundle
path with diagnostic environment flags cleared.

### Uniform-prefix live blur

When Graphite reports a uniform pending clear and the group's images are
CPU-readable, NXKit paints the reduced live backdrop into a raster
surface. The synchronous Gaussian reads that surface before subsequent
layers paint, and Metal composites the resulting patches. Other scenes
keep the GPU backdrop capture. The raster regression checks motion behind
the material, overlapping blurs, and identical sample bounds with new
paint between the two requests.

The first sustained run of the retained build captured 18 matching
375-point swipes at 360 points per second on the iPhone 15 Pro Max. Low
Power Mode was off and the phone reported Fair thermal state. Fifteen
swipes presented each measured frame at 120 Hz. The combined average was
118.60 fps, with a p95 presentation interval of 8.335 ms and a maximum of
16.67 ms. Median GPU time fell from 9.98 to 5.11 ms and p95 was 6.67 ms.
The same five badge crops differed from the previous live path by
0.57–1.74 RGB levels per channel on average, on a 0–255 scale at 360-pixel
capture height. The retained build was measured without detailed GPU pass
counters enabled. The trace is in
[the device run](../build/bookmarks-live-120/no-copy.csv).

A repeat on the same device started at Nominal and reached Fair thermal
state. The 18 measured swipes averaged 119.26 fps. Of 2,005 presentation
intervals, 1,993 were one 120 Hz refresh apart. Five of the twelve longer
intervals had an intervening render tick that produced no drawable. The
other intervals include a 16.90 ms GPU outlier on the first swipe. The
median GPU time was 5.09 ms and p95 was 6.76 ms. The repeated badge crops
had the same measurements. Model tests, six focused renderer and UIKit
test suites, and iPhoneOS and Simulator builds passed.
[Repeat trace](../build/bookmarks-live-120/repeat.csv)

A separate sparse Metal counter run sampled 59 GPU render passes in two
moving frames with 12 badge blurs, including seven drawable-sized passes.
The earlier grouped GPU path sampled 122 passes, including nine
drawable-sized passes, at the same badge count. The retained frames had
no reduced-mirror GPU render passes. CoreDevice install sequence 6132
matched the subsequent regular launch without diagnostics.
[Counter trace](../build/bookmarks-live-120/retained-passes.csv)

## Cached bookmark badge control · 7 December 2026

Historical comparison. The cached-cover implementation was removed when
live backdrop sampling was restored.

Repeated five 375-point drags at 360 points per second on the same live
Bookmarks grid on iPhone 15 Pro Max, iOS 27.3 build `24C5058a`. Both
baseline and final runs started at fair thermal state with Low Power
Mode off. The moving windows measured via Metal presentations rose from
57.6 to 120.0 fps. All intervals in the final measured windows were
8.34 ms. Median GPU command-buffer time fell from 19.11 to 5.41 ms.

The cached build kept the blur behind the bookmark labels. Five matched
badge crops from the 360-pixel-high before and after device captures
differed by 0.43–1.17 on average per RGB channel on a 0–255 scale.
The 3× raster test checks a solid background with a colorful rounded cover,
reuse across a scroll translation, and refresh after editing the cover.
The model tests, corner rendering, layer mask, collection/search, and
iPhoneOS builds passed. CoreDevice install sequence 5828 installed the
final version and the ordinary launch used the new bundle path.

## Bookmarks scroll and purchased chapter access · 7 December 2026

Replayed five 375-point drags at 360 points per second on the live signed-in
Bookmarks grid. Metal drawable presentation timestamps were sampled during
the moving portion of each drag on an iPhone 15 Pro Max (430 × 932 points
at 3×, iOS 27.3 build `24C5058a`). The screen advertised 120 Hz and Low
Power Mode was off.

| Badge rendering | Presented fps | Median / p95 frame interval | Median GPU command buffer |
| --- | ---: | ---: | ---: |
| Original | 57.6 | 16.67 / 25.01 ms | 19.11 ms |
| Original with sparse Metal counters | 57.7 | 16.67 / 25.01 ms | 18.86 ms |
| Direct backdrop filter trial | 57.8 | 16.67 / 25.01 ms | 18.59 ms |
| Blur bypass for attribution only | 120.0 | 8.34 / 8.34 ms | 5.60 ms |

Original CPU layout was 0.26 ms at p95. The sparse trace sampled 155–179
render passes per moving frame, including 19–22 at drawable size.
The first run started at fair thermal state and the three replays
started at nominal. The original with counters at nominal still presented
at about 58 fps. The regular build retains the original badge rendering.

An on-device fixture verified that chapter lists show a server-reported
purchase as available, an unpurchased paid chapter stays locked,
and requests for the purchased chapter's page metadata succeed with the
fixture account but fail as a guest or after sign-out. The model tests and
arm64 iPhoneOS build passed. CoreDevice install sequence 5804 replaced
the temporary diagnostic app with the regular build and confirmed launch.
Live purchased-chapter access remains unverified.

## Email sign-in and bookmarks · 7 December 2026

Ran the flow on the iPhone 18 Pro Max Simulator (440 × 956 points, 3×,
iOS 27.3 build `24C5049d`), using a fixture transport in a test build.
The software keyboard entered an email address and a password, the alert
masked the password, and Profile displayed the returned account. Profile
Details opened the bookmarks grid. The fixture verified both pages of
bookmarks and the account authorization header, and the filter showed
the expected category. Title Details changed, removed, and added a
bookmark using the Swift reference's JSON payloads. Its checkmark tracked
the selection, and the library reloaded after the last removal. Signing
out returned Profile to the signed-out state.

The native UIKit probe confirmed initial focus in the email field and
minimum spacing in the final delegate-sized grid row. The NXKit alert
still uses its existing panel and action treatment. Live credentials,
production writes, and session restoration through the iPhone Keychain
remain unverified.

`scripts/test.sh`, `UIKitCollectionListSearchTests`, and
`scripts/build.sh simulator` passed. The regular build was restored and
launched on the same Simulator. The focused NXKit suite covers alert
field order, secure text masking, background control hit testing and grid
spacing.

The arm64 iPhoneOS 27.1 builds installed on iPhone Pro XITRIX (iPhone 15
Pro Max, iOS 27.3 build `24C5058a`). CoreDevice recorded install sequences
5748 for NXKit Demo and 5756 for ReManga. Both processes launched from
the new bundle paths. The account flow was exercised with the Simulator
fixture above.

## Scroll pocket during large-title rubber banding · 5 December 2026

The short-list regression reproduced excess top-pocket strength during a
partial collapse and excess blur height during a deep pull. With the fix,
the soft pocket tracked the visible bar plus its normal 12-point taper
through the hold and return. The test also covered additional safe area
and verified that the pocket cleared at rest.

Replayed the same 220-point upward pull on ReManga's short Profile list in
Light appearance on the iPhone 18 Pro simulator (402 × 874 points, 3×,
iOS 27.3 build `24C5049d`). In the held inline-title frame, the Accounts
heading stayed sharp. The first row retained blur where it moved behind
the inline bar. The previous build blurred both zones during the hold.

The ReManga simulator build and model tests passed, as did the host
navigation, interactive navigation, scroll-edge rendering, and scroll
physics suites.

Both arm64 iPhoneOS 27.1 builds installed and launched on iPhone Pro XITRIX
(iPhone 15 Pro Max, iOS 27.3 build `24C5058a`). CoreDevice verified the
new NXKit Demo and ReManga processes.

## Physical edge-swipe back pacing · 4 December 2026

Replayed four cancelled edge swipes and one completed swipe from ReManga
Details to Catalog. The device was iPhone Pro XITRIX (iPhone 15 Pro Max,
430 × 932 points at 3×, iOS 27.3 build `24C5058a`), at 120 Hz maximum,
nominal thermal state, and with Low Power Mode off. Endpoint screenshots
confirmed that cancellation stayed on Details and completion returned to
Catalog. A separate probe repeated the input and joined the outgoing
card's transform to actual Metal drawable presentation timestamps.

| Phase | Distinct presented card positions per second |
| --- | ---: |
| While the finger was moving, all five swipes | 119.7 |
| Moving part of the four cancelled releases | 115.2 |
| Moving part of the completed release | 110.7 |

During the drags, 405 presentation intervals were 8.3 ms and one was
16.7 ms. The release occupied about 0.5 seconds, but the outgoing card
reached the endpoint after 208–217 ms of presented motion. The remaining
283–300 ms held the card within 0.01 points of that endpoint. The shared
timeline clamps its progress as the release spring overshoots, while the
completion gate continues to run. The single completed release had two
16.7-ms intervals during the moving portion. Its moving frames used
10.1 ms median and 17.7 ms maximum GPU time.

Both replay suites passed. The position probe was removed from source,
and the original signed ReManga build was restored and relaunched.

## Physical Profile scroll pacing · 4 December 2026

Replayed four 170–215-point upward pulls at 290 points per second in
ReManga's short Profile list on iPhone Pro XITRIX (iPhone 15 Pro Max,
430 × 932 points at 3×, iOS 27.3 build `24C5058a`). The display advertised
120 Hz, Low Power Mode was off, and the thermal state was nominal. The
table uses actual Metal drawable presentation timestamps. It excludes
the idle periods between the pull and spring-return bursts.

| Phase | Installed build | Single layout pass |
| --- | ---: | ---: |
| Upward drag | 114.6 fps | 113.4 fps |
| First 300 ms of spring return | 116.5 fps | 116.5 fps |
| Remaining spring tail | 74.6 fps | 75.9 fps |

Most gaps longer than 12 ms had a render-loop cycle between submissions
that did not submit a frame. The late spring accounted for 25 of the 29
such return gaps in the baseline. Scroll motion rounds offsets to device
pixels and clean frames are skipped. The trace did not record individual
touch delivery or offset changes, so it cannot attribute every gap to a
specific cause. During the upward pull, baseline p95 GPU work was 8.26 ms
and p95 drawable acquisition was 5.45 ms. The render-frame layout timer
excludes synchronous layout triggered while draining input.

Removed the eager navigation-bar arrangement so the normal layout pass
arranges accessories once with the final frame. The four focused host
suites passed. The change did not show a repeatable presentation-rate
gain in this comparison. The original signed ReManga was restored and
its launch verified after the temporary build ran.

## Large-title motion during short-list rubber banding · 4 December 2026

Replayed a 220-point upward drag on the same iPhone 18 Pro simulator
(402 × 874 points, 3×, iOS 27.3 build `24C5049d`) in Light appearance.
The native title-only fixture used 493 points of content, matching the
height of the ReManga Profile list. The native bar went from 106.7 points
to the 54-point inline row and back. The ReManga recording showed the
large Profile title giving way to the inline title during the hold and
returning after release.

The routed-touch tests sampled intermediate title collapse and spring
return on lists with and without search. All five focused navigation,
list, and scroll suites and the ReManga model tests passed. ReManga
built and ran on the simulator.

The arm64 iPhoneOS 27.1 builds of NXKit Demo and ReManga installed and
launched on iPhone Pro XITRIX (iPhone 15 Pro Max, iOS 27.3 build
`24C5058a`). CoreDevice verified both newly installed processes.

## Large titles and search on short lists · 4 December 2026

The native probe ran in Light appearance on the iPhone 18 Pro simulator
(402 × 874 points, 3×, iOS 27.3 build `24C5049d`). It used a large title and
stacked search over collections with content heights of 0, 595, 668, 715,
and 890 points. After a held 220-point upward drag and release, the 0-
and 595-point fixtures returned to the expanded bar. The 668-, 715-,
and 890-point fixtures settled at the inline bar. Dragging back down
restored the large title and search.

The NXKit routed-touch tests used a self-sizing compositional list and
checked both rows fitting, only the title fitting, and neither fitting.
The requested title-only policy keeps the full title and settles search
completely closed. The tests also cover recovery after content becomes
shorter, continued access to the full search row when pulling back, and
explicitly pinned search.

Five focused navigation, list, and scroll suites and ReManga's model
tests passed. The ReManga simulator build showed Profile with the fully
expanded 106-point bar above its 493-point list and opened Catalog search.
The live application smoke test reached the reader and stopped when the
source returned a paid chapter.

The arm64 iPhoneOS 27.1 builds of NXKit Demo and ReManga installed and
launched on iPhone Pro XITRIX (iPhone 15 Pro Max, iOS 27.3 build
`24C5058a`). CoreDevice found both newly installed processes.

## Short collection-list bounce · 4 December 2026

On the iPhone 18 Pro simulator, 402 × 874 points at 3× on iOS 27.3
(`24C5049d`), a UIKit probe found vertical short-content bounce enabled
for both list construction paths, including empty collections. Plain flow
layouts left it off. Installing a list after flow enabled the default,
which survived a later flow layout. An explicit `alwaysBounceVertical =
false` survived installation of a list, even when set while still on flow.

NXKit's routed-touch suite covered empty and one-row lists, spring return,
the fitting horizontal axis, and explicit opt-outs. The scroll physics,
content-scroll selection, navigation, and ReManga model suites passed.
The ReManga simulator build opened History, Downloads, and Profile.
Gesture assertions ran in the shared NXKit test fixture.

Both apps built for arm64 with the iPhoneOS 27.1 SDK. CoreDevice confirmed
installation, launch, and the new processes on iPhone Pro XITRIX
(iPhone 15 Pro Max, iOS 27.3 build `24C5058a`).

## Default scroll-view edge bounce · 4 December 2026

Replayed 160-point outward drags at both ends of the same 30-item menu in
Light appearance on the iPhone 18 Pro simulator, 402 × 874 points at 3×,
on iOS 27.3 (`24C5049d`). In the held portion of the recording, the first
row moved about 76 points in UIKit and 71 in NXKit. The last row moved
about 76 points in UIKit and 71 in NXKit. Both apps returned the rows to
their resting positions after release.

The six focused host suites for scroll physics, scroll-content touch
delivery, controls in scroll views, gestures, buttons and menus, and the
Demo list passed. The NXKit Demo and ReManga simulator builds and ReManga
model tests passed.

Both apps built for arm64 with the iPhoneOS 27.1 SDK. CoreDevice confirmed
installation, launch, and the new processes on iPhone Pro XITRIX
(iPhone 15 Pro Max, iOS 27.3 build `24C5058a`). The gesture comparison
was run on the simulator.

## Interactive glass while a long menu scrolls · 4 December 2026

Replayed the same 240-point in-menu drag in the UIKit reference and NXKit
Demo on the iPhone 18 Pro simulator, 402 × 874 points at 3×, on iOS 27.3
(`24C5049d`). Both lists scrolled and cleared the row highlight without
activating an action. The button regression checks that the glass remains
pressed and that its light follows further movement after the scroll pan
cancels row tracking. Releasing settles the glass and keeps the menu open.

The Demo's long-menu and outside-pan tests, button, navigation, and
glass-container suites, ReManga simulator build, and model tests passed.
The existing opening-frame check failed in the concurrent run and passed
when the button suite ran by itself.

Built both apps for arm64 with the iPhoneOS 27.1 SDK. CoreDevice confirmed
installation and launch of NXKit Demo and ReManga on iPhone Pro XITRIX
(iPhone 15 Pro Max, iOS 27.3 build `24C5058a`) and found both newly
installed binaries in the process list. The gesture was exercised on the
simulator.

## Shared Liquid Glass presentation polish · 4 December 2026

Compared the six-action shared navigation menu on the iPhone 18 Pro
simulator, 402 × 874 points at 3×, on iOS 27.3 (`24C5049d`) in Light
appearance. The silhouette trace uses the dominant bright outline at a
fixed threshold. Opening aligns on the first visible contraction of the
source. Dismissal aligns on the first eight-point drop of the pane. Mean
absolute errors are sampled every 12.5 ms from 25 through 225 ms.

| Phase | Measure | Previous NXKit | Updated NXKit |
| --- | --- | ---: | ---: |
| Opening | Width | 31.6 pt | 9.4 pt |
| Opening | Height | 48.4 pt | 16.7 pt |
| Opening | Top edge | 13.5 pt | 8.0 pt |
| Dismissal | Width | 9.0 pt | 11.6 pt |
| Dismissal | Height | 32.7 pt | 6.2 pt |
| Dismissal | Top edge | 14.4 pt | 7.0 pt |

The final settled six-action pane still sits about 13 points farther to
the right in the Demo fixture. The native shoulder tapers more sharply
and its refracted symbols differ during the stretch. The trace measures
bright material coverage and does not resolve every optical difference.

The matched Demo recordings also cover the glass-backed controller zoom.
The compact-panel regression verifies simultaneous motion for both
temporary glass members and restores both backdrops and authored layout.
Button, navigation, glass-container, shared presentation, and outside-pan
tests passed, along with the ReManga simulator build and model tests.
The motion comparison used simulator recordings. Both polished arm64
builds compiled with the iPhoneOS 27.1 SDK, installed, and launched on
iPhone Pro XITRIX, an iPhone 15 Pro Max running iOS 27.3 (`24C5058a`).
CoreDevice confirmed both new app processes.

## Parallel menu and presenter motion · 4 December 2026

Compared the six-action shared navigation menu on the iPhone 18 Pro
simulator, 402 × 874 points at 3×, on iOS 27.3 in Light appearance. The
presenter and menu move on the same recorded opening frames. On dismissal
the returning pane stays elongated while the presenter widens, then fades
as the outlines reunite. The silhouette and timing still differ from the
native reference. The attached dark Catalog screenshot supplied the
return-shape reference for this change.

The seven-row button regression checks simultaneous motion, the visible
oval, and the hidden endpoint at the scrolled presenter's current center.
The button, navigation, and glass-container suites passed. The Demo's
shared presentation and outside-pan UI tests, ReManga simulator build,
and ReManga model tests passed. This revision was verified on the simulator.

## Menu opening and closing geometry · 4 December 2026

Compared the four-action standalone menu and shared navigation platter in
the native reference and NXKit Demo on the iPhone 18 Pro simulator, 402 ×
874 points at 3×, on iOS 27.3 in Light appearance. The standalone source
contracts toward the expanding menu and grows back during the return. The
test checks the small circular endpoints and their position relative to
the button. The exact silhouette and timing of the glass bridge still
differ in the recordings.

## Standalone button foreground during a menu morph · 4 December 2026

The 3× raster test checks that a button marker remains visible above the
menu backdrop and that toggling the marker leaves the nearby glass pixels
unchanged. The button, navigation, and glass container suites passed.

## Menu dismissal while its source scrolls · 4 December 2026

The button regression moves the scroll view 65 points during dismissal
and checks that the returning circle reaches the button's new center. The
Demo simulator test checks that the outside pan scrolls underneath the
closing menu. The NXKit Demo and ReManga simulator builds and the ReManga
model tests passed. Both updated arm64 apps built with the iPhoneOS 27.1
SDK, installed, and launched on iPhone Pro XITRIX, an iPhone 15 Pro Max
running iOS 27.3 (`24C5058a`). CoreDevice confirmed both new app processes.
The menu interaction comparison used the simulator recordings.

## Navigation symbols during menu collapse · 4 December 2026

The 3× raster test reproduced the late menu glass painting over a
navigation symbol before the fix. With the new ordering, the symbol draws
on top and toggling it leaves the surrounding refracted glass pixels
identical. The menu foreground refraction tests still pass at 1×, 2× and
3×. The navigation and button suites also passed.

The native UIKit and NXKit Demo captures exercised shared and separate
navigation buttons on an iPhone 18 Pro simulator, 402 × 874 points at
3× on iOS 27.3. The NXKit outside-pan test, ReManga simulator build and
model tests also passed. Both updated arm64 apps built with the iPhoneOS
27.1 SDK, installed, and launched on iPhone Pro XITRIX, an iPhone 15 Pro
Max running iOS 27.3. CoreDevice confirmed both new app processes.

## Menu outside tap and pan · 3 December 2026

The matched UIKit and NXKit tests passed on the iPhone 18 Pro simulator
at 3× on iOS 27.3. An outside tap dismissed the menu without moving the
scroll view or activating the button underneath. A drag from the same
point dismissed the menu and scrolled the underlying view without
activating the button.

The NXKit button test also checks that the underlying pan begins while
the menu overlay is still mounted, with responder cancellation enabled
and disabled. Five focused NXKit suites passed, along with the portable
menu tap, drag, and scrolling XCUITests. The ReManga simulator build and
model tests passed. Both updated arm64 apps built with the iPhoneOS 27.1
SDK, installed, and launched on iPhone Pro XITRIX, an iPhone 15 Pro Max
running iOS 27.3. CoreDevice confirmed both new app processes.

## Menu row easing and long pulls · 3 December 2026

The supplied phone recordings showed greater pane elongation in UIKit.
A matched eight-row fixture used an iPhone 18 Pro simulator, 402 × 874
points at 3×, on iOS 27.3 build `24C5049d` in Dark appearance. During
the held 652-point pull, the native top and bottom edges moved down
about 23 and 45 points. The previous NXKit build moved 4 and 12 points.
The updated build moved 22 and 45 points. Both UIKit and the updated
NXKit pane narrowed by about 16 points with the trailing edge aligned.

The updated Metal Demo passed the long-pull, tap-and-pan, and scrolling
XCUITests. Four focused NXKit suites passed, including menu row easing
and release from a long pull. The ReManga simulator build and model tests
passed. The updated arm64 Demo and ReManga both built with the iPhoneOS
27.1 SDK, installed, and launched on iPhone Pro XITRIX, an iPhone 15 Pro
Max running iOS 27.3. CoreDevice confirmed processes for both new app
bundles. The gesture comparison used the simulator.

The follow-up switches the row selector to ease-out at the same 100 ms
duration. The focused button suite verifies the early movement of the
highlight, and both simulator builds and the ReManga model tests passed.
Both ease-out builds also built with the iPhoneOS 27.1 SDK, installed,
and launched on iPhone Pro XITRIX.

## Glass contact lighting and menu row motion · 3 December 2026

The native UIKit and NXKit comparison used an iPhone 18 Pro simulator at
402 × 874 points and 3× on iOS 27.3 build `24C5049d`. Matching XCTest
gestures drove compact and large interactive panels, a navigation menu,
and a standalone menu in Dark appearance over the same flat gray
backdrop. At the final compact-panel hold, luma gains at the original and
new finger locations were about +45/+50 in UIKit and +48/+52 in NXKit.
The standalone menu's edge moved about a point in both apps during the
in-pane drag. The native capsule glided between rows.

The five focused NXKit suites passed, including the native spring-trace
replay, press-light locality and diffusion, and row-capsule retargeting.
The updated Demo's Metal capture, tap-and-pan test, and scrolling test
passed. The ReManga simulator build and model tests passed. The lighting
capture covers regular glass in Dark appearance. Both updated arm64 apps
built with the iPhoneOS 27.1 SDK, installed, and launched on iPhone Pro
XITRIX, an iPhone 15 Pro Max running iOS 27.3. CoreDevice confirmed that
both new app processes were running. The visual comparison used the
simulator.

## UIMenu glass interaction, density, and stacking · 3 December 2026

The focused NXKit button, glass container, and navigation tests passed. The
press and drag test checks the shared glass and foreground transform and
its return to rest. The raster test resolves alternating one-device-pixel
columns at 2× and 3× during active refraction. The navigation test checks
that a search accessory is visible before presentation and after dismissal,
and is covered by the menu material while open, for shared and separate bar
buttons.

The updated NXKit Demo and ReManga built and ran on the iPhone 18 Pro
simulator at 402 × 874 points and 3× on iOS 27.3 build `24C5049d`. The
Demo's Metal-rendered tap, row drag, source drag, and scrolling XCUITests
passed. ReManga's Catalog captures in Light and Dark showed the search
field sampled behind the sort menu, with the original field visible after
dismissal. The ReManga model tests passed. The updated ReManga and NXKit
Demo arm64 builds passed with the iPhoneOS 27.1 SDK. Both updated apps
installed and launched on iPhone Pro XITRIX, an iPhone 15 Pro Max running
iOS 27.3. CoreDevice confirmed processes for both newly installed bundles.
Menu visuals and gestures were verified on the simulator.

## UIMenu content and touch · 3 December 2026

Native UIKit and the NXKit Demo used an iPhone 18 Pro simulator in portrait
at 402 × 874 points and 3× scale on iOS 27.3 build `24C5049d`. The two apps
used matching menu cases in Light and Dark appearance. The comparison
included text, symbols, disabled and selected actions, compact layouts,
deferred loading, nested menus, scrolling, and tap and pan input.

The ReManga simulator build and model tests passed. The focused NXKit
`ButtonTests`, `UIKitNavigationTests`, and `DemoListScrollTests` suites
cover the shared implementation and the Demo catalog entry. Simulator
Metal capture initially crashed while releasing an autoreleased command
buffer in the non-ARC build. Retaining the presented command buffer made
production-renderer captures possible.

The menu was compared in standalone fixtures. A matched ReManga screen
capture and physical iPhone, Android, and Switch interaction runs are
pending.

The arm64 iPhoneOS 27.1 SDK builds of ReManga and NXKit Demo installed on
iPhone Pro XITRIX, an iPhone 15 Pro Max running iOS 27.3. The phone listed
ReManga 0.1.0 and ThorVGApp 0.0.1, both build 1. The Demo used runtime Metal
shader compilation because the bundled shader catalog targets a different
renderer revision. iOS blocked both foreground launch checks while the
phone was locked.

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

## UIViewController presentation · 5 December 2026

- Reference and Demo ran on the same iPhone 18 Pro simulator, iOS 27.3
  (24C5049d), at 402 × 874 points and 3× scale. The matrix exercised 21
  presets and six zoom combinations across the button and navigation item
  sources. Both builds passed expansion, short-pull cancellation, release to
  dismiss, and the locked sheet check.
- UIKit resolved medium as 435.68 points from 778 points on iPhone 18 Pro
  and 427.28 points from 763 points on iPhone 17e. Both are 56% of the
  available detent range. On iPhone 18 Pro, the light medium sheet content
  marker moved from y=541 to y=496 in NXKit and matched UIKit's marker
  bounds of x=143–259 and y=496–505 points. The custom detent marker
  matched at y=684–693 points.
- The paired scroll tests on iPhone 17e passed. A drag in the scroll view
  expanded the sheet with the setting enabled and kept the sheet at its
  original detent with the setting disabled.
- Simulator recordings include presentation, dismissal, both zoom origins,
  an expanding sheet and cancelled, successful and blocked pulls. Recorded
  frame timestamps and comparison commands are in the comparison harness.
  Some animation, material and chrome differences remain. The simulator
  capture does not establish a hardware refresh-rate result.
- ReManga model tests and Simulator build passed. Focused Core sheet,
  UIKit sheet and UIKit navigation suites passed.

[Presentation comparison harness](../ThirdParty/NXKit/Demo/PresentationComparison/README.md)

### iPhone installation · 5 December 2026

The arm64 NXKit Demo and ReManga builds used the iPhoneOS 27.1 SDK.
CoreDevice installed both on iPhone Pro XITRIX (iPhone 15 Pro Max) at
installation sequences 5036 and 5044, respectively. Both launched and
appeared in the process list at their new installation paths. Presentation
gesture and animation measurements are from the simulator.

## Card elevation, body pans and zoom snapshots · 5 December 2026

Compared the UIKit reference and NXKit Demo on the iPhone 18 Pro simulator
with iOS 27.3 (24C5049d), at 402 × 874 points and 3× scale.

| Background depth | Dark base | Dark elevated | Increased contrast base | Increased contrast elevated |
| --- | --- | --- | --- | --- |
| Primary | #000000 | #1C1C1E | #000000 | #242426 |
| Secondary | #1C1C1E | #2C2C2E | #242426 | #363638 |
| Tertiary | #2C2C2E | #3A3A3C | #363638 | #444446 |

Both plain and grouped backgrounds use these dark values. In light mode,
elevation leaves the backgrounds unchanged. The light gray slots are
#F2F2F7 at normal contrast and #EBEBF0 at increased contrast. The fourteen
other sampled semantic colors kept the same value between levels for each
appearance and contrast setting. UIKit reported elevated levels on page and
form sheets, anchored and adapted popovers, contextual presentations and the
custom card. Full-screen and over-full-screen presentations reported base.

The native dark card's subview resolved to #1C1C1E and the same NXKit swatch
rendered that value. UIKit's rendered sheet material also changes the
composited backdrop. The swatch comparison verifies the semantic color and
trait inheritance.

Paired body pulls covered a large-only sheet, a large sheet that settles at
medium, and a medium sheet that dismisses. NXKit also passed detent expansion,
dismissal cancellation and lock, and the scroll expansion opt-out. The
focused tests verify a continuous handoff from a scrolled offset to a fixed
minimum-height card, as well as native-sized detent changes before
translation. The raster zoom test verifies that the source is suppressed,
that the snapshot stays frozen when the live source changes, and that
the original is restored on completion.

[Presentation comparison harness](../ThirdParty/NXKit/Demo/PresentationComparison/README.md)

The final Demo passed the six zoom cases across body-button and navigation
bar sources and the pull-to-dismiss suite. The frame strip shows the
preserved source artwork aspect ratio and rounded transition outline.
Early content reveal and glass shading still differ from the native zoom.
All six focused host suites, the model tests and the ReManga Simulator build
passed.

### iPhone installation over OpenVPN · 5 December 2026

Both iPhoneOS 27.1 builds passed signature verification, and their
provisioning profiles included the iPhone 15 Pro Max. The Mac reached the
iPhone over OpenVPN, but CoreDevice returned error 1011 for both installs.
The legacy lockdown port and the tested RemotePairing ports were closed.
Neither build installed or launched on the physical device.

With OpenVPN active and the iPhone unlocked on Wi-Fi, CoreDevice connected
over its TCP network transport. NXKit Demo and ReManga installed at
sequences 5052 and 5060, respectively. Both launched, and the device process
list confirmed they were running from the new installation paths.

## Concentric sheet corners and anchored glass transitions · 5 December 2026

Compared the UIKit reference and NXKit Demo on the iPhone 18 Pro simulator
with iOS 27.3 (24C5049d), at 402 × 874 points and 3× scale. The matrix covers
default anchored popovers from body and navigation buttons, plus both origins
for zoomed full-screen controllers, sheets and popovers. Seven of the eight
settled content marker bounds matched. The ordinary body popover differed by
one point vertically. In the medium zoom-sheet capture, the sampled lower
left contour differed by at most one point horizontally across six rows.

Focused Core and UIKit tests cover the source remaining hidden while a zoomed
controller is presented, the shared navigation platter returning on dismissal,
the anchored popover's initial position and queued dismissal, and per-corner
sheet geometry on a window with asymmetric radii. The display-scale snapshot
of a glass-morphing controller is clipped to the pane's frame on each tick.
Popover shadows and refraction during motion still differ from the reference.
UIKit's public examples describe navigation-item popovers and sheet zooms
sharing the same glass handoff as menus.
[Apple's presentation examples](https://developer.apple.com/videos/play/wwdc2025/284/?time=812)

The focused host suites, ReManga model tests, Simulator builds and iPhoneOS
27.1 builds passed. Visual checks used Simulator.

CoreDevice installed the updated iPhoneOS 27.1 builds on iPhone Pro XITRIX
(iPhone 15 Pro Max) at sequences 5068 for NXKit Demo and 5076 for ReManga.
Both launched and appeared in the device process list at their new
installation paths.

## Interactive sheet detents and navigation popover zoom · 5 December 2026

The focused UIKit sheet test samples the presentation layers between the
medium and large detents in both directions. It verifies intermediate
heights, inset and material opacity, contact feedback at rest, and the
cleared touch spring during resize. It also opens a navigation-bar zoom
popover from inside a floating sheet and checks the projected glass origin
and the final live frame while the source's presentation transform changes.

The paired reference uses an iPhone 18 Pro simulator on iOS 27.3
(24C5049d). Its medium-sheet case uses the system material and tests
expansion and collapse. Both builds run full-screen, sheet, and popover
zoom from body and navigation-bar buttons. The simulator captures check
geometry and interaction. They do not measure physical-device frame pacing.

Between the endpoint bands, NXKit recorded 75 distinct vertical marker
positions on expansion and 73 on collapse. UIKit recorded 73 and 75 in
the same interval. Both markers settled at the same medium and large
positions. At the navigation-bar zoom popover's first recorded frame with
a marker wider than 75 points, the marker started at y=149 and settled at
y=146. The previous NXKit capture started at y=168 and settled at y=146.

The paired simulator tests, six focused host suites, ReManga model tests,
and both Simulator and iPhoneOS 27.1 builds passed.
[Apple's sheet material guidance](https://developer.apple.com/documentation/TechnologyOverviews/adopting-liquid-glass)

CoreDevice installed the updated iPhoneOS 27.1 builds on iPhone Pro XITRIX
at sequences 5084 for NXKit Demo and 5092 for ReManga. Both appeared in the
installed-app list. The iPhone denied the Demo launch while locked, and
the ReManga launch request timed out.

## Interruptible sheet swipes and popover glass handoff · 5 December 2026

### Sheet swipes

The focused UIKit sheet test releases a medium sheet toward large, samples
an intermediate height, then reverses it from inside an embedded scroll
view. It checks that the next drag starts at the displayed height, that the
old animation stops driving the card, and that the card reaches medium
within a quarter second. It also checks that a programmatic detent change
can take over from a pending swipe settle. Native and NXKit completed
both swipe directions on the iPhone 18 Pro simulator, iOS 27.3 (24C5049d).
Their settled content markers matched at y=496 points for medium and
y=146 points for large.

### Glass edges

The 3× raster test checks that glass extends past the stationary card edge
under deformation, the controller content stays inside the clip, and the
visible glass receives the card's opacity. The UIKit sheet test checks the
glass's own concentric corner mask.

### Navigation popover zoom

The 3× raster regression covers both ends of the shared glass pass, with
only the suppressed bar source visible and with only the pane visible. The
UIKit sheet test checks that a navigation popover inside a scaled sheet
hands the moving pane off to a live glass backdrop, restores the controller
background on dismissal, and preserves an explicit popover background.

The paired dark-mode captures use the same stage, popover size and bar
origin on the iPhone 18 Pro simulator. Frame inspection checks that the bar
source and pane stay in their respective positions during opening and
closing. The blue stage remains visible through the settled pane in both
builds. Mean RGB over the same interior patch was 84/111/160 for UIKit and
83/112/164 for NXKit. The snapshot of the nested Close control remains
darker in NXKit during opening until the live control samples the backdrop.

Six focused host suites, ReManga model tests, and both iOS simulator builds
passed. Physical iPhone pacing and touch feel remain unverified.

The iPhoneOS 27.1 SDK builds installed on iPhone Pro XITRIX (iPhone 15 Pro
Max) at CoreDevice sequences 5100 for NXKit Demo and 5108 for ReManga.
Both apps launched, and their listed bundle paths matched the new installs.

## Shared sheet glass and controller content · 6 December 2026

The 3× raster test checks that glass and marked content move past their
resting edge together and that the moving rounded outline clips the content.
The sheet test verifies one glass host at medium and large, spring motion
after the optical backdrop fades, and restored geometry after a fullscreen
cover is dismissed. It also starts a scroll pan that cancels responder
touch delivery and checks that the glass remains active while the scroll
offset advances.

On the iPhone 18 Pro simulator, iOS 27.3 (24C5049d), the UIKit and NXKit
horizontal drags returned the same content marker to its resting position.
The paired detent and scroll-handoff tests passed, as did NXKit zoom from
both source locations. The final build also passed the dark elevated
background check. Six focused host suites, ReManga model tests, and both
simulator builds passed. Physical-device touch and pacing were unverified
for this change.

The iPhoneOS 27.1 SDK builds installed and launched on iPhone Pro XITRIX
(iPhone 15 Pro Max). CoreDevice confirmed sequences 5316 for NXKit Demo
and 5324 for ReManga. Both bundle paths matched the new installs.

## Scroll-driven sheet expansion and reversal · 6 December 2026

The routed touch regression keeps the same scroll contact through medium,
an intermediate height, the near-transparent glass just below large, and
the release of the spring at large while the finger is still down. A
second gesture pulls medium partly offscreen, adds lateral drift, and
reverses through medium and large. The test checks that the content offset
stays at the top until the sheet is fully expanded.

Both regressions failed before the fix and passed afterward. Seven focused
host suites, ReManga model tests, and both iOS simulator builds passed. On
the iPhone 18 Pro simulator, iOS 27.3 (24C5049d), UIKit and NXKit passed
the matched scroll handoff, and NXKit passed the detent swipe test.
Physical iPhone behavior remains unverified for this change.

The iPhoneOS 27.1 SDK builds installed and launched on iPhone Pro XITRIX
(iPhone 15 Pro Max). CoreDevice confirmed install sequences 5332 for
NXKit Demo and 5340 for ReManga and listed both new bundle paths.

## Floating sheet flex · 7 December 2026

The iPhone 18 Pro simulator on iOS 27.3 (24C5049d) exposed the sheet's
automatic flex variant and the resolved settings at its 402 × 469.67 pt
medium detent. REA inspection of that runtime's UIKitCore confirmed
quarter-strength in-bounds drag, full-strength outside drag, and a
separate contribution from motion of the panel itself. REA evidence for
the flex calculation is `ev_3030a3397378cf1687ae2614765c5294cc3fcfb28c95ca86f4076378663e11f0`.

A replay fed NXKit's flex model with the native contact travel and sheet
bounds. Across 80 horizontal-drag frames and 78 upward-drag frames, the
largest absolute scale error was 0.21 percentage points and the largest
center drift error was 0.27 pt. This isolates glass motion from differences
in the surrounding detent geometry. The portable panel acceleration
estimator was checked against the trace. Physical iPhone feel and optical
parity remain unverified.

Both simulator app builds, the ReManga model tests, and seven focused
NXKit host suites passed. In the native UIKit and NXKit presentation
fixtures, all six matched simulator gesture tests passed for horizontal
glass drag, medium-to-large detent pan and embedded-scroll handoff.

Both iPhoneOS 27.1 SDK builds installed and launched on iPhone Pro XITRIX
(iPhone 15 Pro Max). CoreDevice confirmed install sequences 5348 for
NXKit Demo and 5356 for ReManga. Both launch paths matched the newly
installed bundles.

## Medium sheet scroll pacing · 7 December 2026

Measured on iPhone Pro XITRIX, iPhone 15 Pro Max, iOS 27.3 (24C5058a),
430 × 932 points at 3×. The display advertised 120 Hz and Low Power Mode
was off. Intervals use Metal drawable presentation timestamps. The replay
used the live Reader Comments screen and the Demo's fixed medium sheet,
with gestures at 310 points per second. Screenshots confirmed the Comments
transition reached large and the same gesture scrolled the list.

### Reader Comments handoff

| Central expansion window | Original | Revised |
| --- | ---: | ---: |
| Largest gap between presentations | 267 ms | 54 ms |
| Slowest row-sizing pass | 285 ms for 320 rows | 46 ms for 20 rows |
| Rows measured across the window | 620 | 20 |

The revised trace measured one newly arrived page during the expansion.
During the subsequent scroll at large, the longest presentation gap went
from 358 ms to 50 ms. Live paging and thermal state varied between runs,
so these describe the sampled gestures. The screenshots matched chapter
content and starting comments on both runs.

### Fixed medium sheet

With glass active, the four measured drag segments in the revised Demo
presented at 35–60 fps with no row-sizing calls. In the same build with only
the sheet optical draw bypassed, they presented at 76–120 fps. The first
matched drag dropped from 28.1 ms to 5.8 ms median elapsed GPU command-buffer
time and rose from 59.5 to 120 fps. Both drag runs reported a serious thermal
state. The later control drags still had missed frames, with drawable and
GPU stalls in the trace. The bypass was removed. Normal medium-sheet
scrolling still falls short of sustained 120 fps on this device.

Six focused NXKit suites and ReManga model tests passed. Both apps built
for iPhoneOS and the simulator. The temporary profiling builds were replaced
with the previously installed signed apps after the test.

The final builds were subsequently installed and launched on the same
iPhone. CoreDevice confirmed install sequences 5540 for NXKit Demo and 5548
for ReManga. Both launches used the newly installed bundles.

## Floating sheet rendering optimization · 7 December 2026

Measured on the iPhone 15 Pro Max, iOS 27.3 (24C5058a), at native 3× scale
with Low Power Mode off. Four matched drags at 310 points per second used
the Demo's fixed medium sheet. The intervals use Metal drawable presentation
timestamps. The new path shares blur reductions and removes the separate
unfiltered input layer for the clipped material. The renderer retains the
original optical sampling parameters and the glass interaction model.

At the resting detent, the matching physical screenshot differed by at
most one RGB code value in the tested region. A 3× raster test over a
high-contrast backdrop checked resting and warped geometry with active
contact lighting. The largest channel difference was two code values in
both poses. The native blur and lighting references and sheet gesture
regressions passed.

Reader Comments completed the live expansion and subsequent large-detent
scroll on the same device. The sampled expansion had a longest gap of
42 ms and measured one newly arrived page of 20 rows. The Demo run
immediately afterward entered serious thermal state and presented at
41–58 fps across the four samples.

| Fixed medium sheet | Previous build | Final build, isolated replay |
| --- | ---: | ---: |
| Presented rate across four drag samples | 53.7–64.6 fps | 89.1–90.4 fps |
| Median elapsed GPU time per drag | 26.1–27.3 ms | 18.2–18.7 ms |
| Slowest frame gap across all four samples | 95.9 ms | 16.7 ms |

The previous build reported nominal thermal state during these samples.
The final isolated replay still reported serious thermal state. The final
build missed some 8.33 ms presentation intervals in every drag, so it
did not sustain 120 fps. An experimental Metal display-link policy lowered
throughput in this fixture and was removed along with the other probes.

Eight focused host suites and the ReManga model tests passed. Both apps
built for iPhoneOS and the simulator. The verified builds were installed
as CoreDevice sequences 5692 for NXKit Demo and 5700 for ReManga.

## Floating sheet scrolling in Simulator · 7 December 2026

Replayed the same four fixed-medium Demo drags at 310 points per second
on the iPhone 18 Pro Max simulator with iOS 27.3 (24C5049d), 440 × 956
points at 3×. Both runs reported nominal thermal state. The simulator was
in dark appearance and the Demo window was set to light. The baseline
redrew 35 views per profiled frame because every trait poll reapplied
the window's override.

| Fixed medium sheet | Previous build, isolated replay | Updated build |
| --- | ---: | ---: |
| Median main-thread frame work across the four drags | 10.45–13.04 ms | 1.52–2.42 ms |
| Longest main-thread frame | 27.66 ms | 3.40 ms |
| Median elapsed GPU time across the four drags | 1.85–1.97 ms | 1.72–1.84 ms |
| Frames meeting the 8.33 ms CPU and GPU budgets | 2 / 125 | 134 / 134 |
| Longest interval between submissions | 45.04 ms | 19.44 ms |

CPU and GPU time are measured independently so the budget counts require
both samples to meet the target. The highest sum of the two measurements
was 5.38 ms in the updated Demo. CPU time includes drawable acquisition.
The simulator exposed a 60 Hz display, and NXKit's iOS diagnostics do not
record actual Metal presentation timestamps in Simulator. The test
verifies renderer work against the 120 fps budget for this fixture.

The resting Demo screenshot matched pixel for pixel in the tested region
between the status bar and system home indicator. At 3×, the cached and
uncached graphs also matched exactly while the backdrop changed and the
sheet was warped with active contact lighting. The sheet, interaction,
blur, profile, lighting, corner and trait regressions passed.

The live Reader Comments replay opened at medium, dragged the sheet to
large, and continued scrolling the chapter's comments. Screenshots
confirmed both detents, the list movement, and loaded avatars. The final
expansion had 66 of 68 sampled frames within both 8.33 ms budgets. The
following scroll had 33 of 35. The longest CPU frame was 10.91 ms during
expansion and 15.33 ms during scrolling. In the first replay before
deferring avatars, one expansion frame spent 106.93 ms in submission
while the renderer added pipelines. Across these two live runs, median
fitting time for 20-row batches was 13.20 ms before deferring avatar work
and 6.99 ms afterward. The live pages and arrival times can vary.

NXKit Demo and ReManga both built and ran on this simulator. ReManga's
model tests passed. This follow-up used Simulator only.

The same updated sources were then built with the iPhoneOS 27.1 SDK and
installed on the iPhone 15 Pro Max running iOS 27.3 (24C5058a). CoreDevice
confirmed installation sequences 5732 for NXKit Demo and 5740 for ReManga.
Both launch paths matched the newly installed bundles. This deployment
verified launch. The scrolling benchmarks above were run in Simulator.

### 2026-12-23 · iPhone launch with a populated cache

Measured three process launches before and after the cache change on the same
iPhone 15 Pro Max, iOS 27.3 (24C65), arm64 RelWithDebInfo, with about 5,500
entries in the existing image cache directory. Each launch used the regular
app flow with the previous process terminated. Temporary steady-clock probes
started at runApplication and ended after the first swapBuffers call.

| Elapsed time in ms | Before | After |
| --- | --- | --- |
| Services constructor | 2335, 2266, 2509 | 2, 9, 9 |
| First frame submitted | 2471, 2434, 2647 | 216, 195, 168 |

In the optimized build the first drawable callback with a nonzero Metal
presentation timestamp arrived at 261, 249 and 202 ms. The baseline probe
only observed the first drawable, which could be dropped, so the comparison
uses submission time. Measurements exclude process startup before the app
entry point and do not measure network content readiness. Probes were removed
after profiling. Portable model tests cover the inclusive budget boundary,
sidecar cleanup, temporary files, eviction order and pinned downloads.

### 2026-12-23 · Catalog session restoration

The macOS CatalogStartupTests target uses the real main queue, services and
Catalog view model with isolated token storage and a fixture transport. Run
`cmake --build build/macos --target CatalogStartupTests && build/macos/CatalogStartupTests`
after configuring macOS. Ten repeated runs passed for both response orders,
in-place bookmark labels, one loading state and one authorized Catalog request,
sign-out, a rejected token before profile delivery, and guest startup.

### 2026-12-23 · Catalog scrolling on iPhone 15 Pro Max

iOS 27.3 (24C65), 430 × 932 points at 3×, 120 Hz, Low Power Mode off.
An instrumented RelWithDebInfo build used a temporary display-link callback
requesting 120 Hz after Catalog populated. The four-second segments moved
from y=150 to 1050 and back, down to 5750, back to 150, then repeated the
initial pass. The offset was capped at the loaded content extent. FPS uses
distinct nonzero Metal presentation timestamps within each segment.

| Segment | Original FPS | Revised FPS | Longest gap before / after |
| --- | ---: | ---: | ---: |
| Near top | 96.7 | 119.7 | 20.84 / 12.50 ms |
| Paging | 111.9 | 120.0 | 133.36 / 8.34 ms |
| Return | 115.6 | 120.0 | 20.84 / 8.34 ms |
| Repeat | 100.2 | 120.0 | 20.84 / 8.34 ms |

Median GPU command-buffer time on the repeat went from 9.19 to 5.45 ms.
The original trace rejected grouped blur throughout the populated grid.
With grouped blur and incremental append, the repeat reached 120 fps, but
paging still hit the loaded boundary for 150 ms. One viewport of lookahead
removed that wait in the final replay. Live network responses and cached
covers can vary. Thermal state was nominal before and fair afterward.
The replay does not measure touch latency or guarantee sustained 120 Hz.
The temporary callback was removed for the installed build.

## 2026-12-23 Catalog to details transitions

ReManga RelWithDebInfo on iPhone 15 Pro Max, iOS 27.3 (24C65), Low Power
Mode off. A temporary display-link replay opened the first Catalog item
three times, popped twice and drove the gesture recognizer to 68% over
one second before release. FPS uses distinct Metal presentation timestamps
during the first half second of each animation and the full drag.

| Phase | Baseline FPS | Live rendering FPS |
| --- | ---: | ---: |
| First push | 62.8 | 97.8 |
| Warm pushes | 74.3 / 72.2 | 109.1 / 105.0 |
| Pops | 73.8 / 70.3 | 98.9 / 70.3 |
| Drag | 71.7 | 75.9 |
| Settle | 78.6 | 86.7 |

Single runs with live loading, fair baseline thermal state and nominal
final thermal state. Drag intervals above 20 ms increased from 13 to 19.
The first push still had a 37.5 ms gap. This replay cannot establish
finger latency or consistent 120 Hz. The installed build omits the replay.

The 3× raster test checks new colors on both sides of a stationary swipe,
partial dimming and cancellation. The interactive suite also reports a
glass extent mismatch reproduced with unmodified navigation sources.

## 2026-12-23 Glass tint handoff

The ButtonTests raster harness reads resolved shader uniforms from the
source, temporary button material and pane. It exercises a prominent glass
button, a neutral menu, reversal before opening completes, full dismissal,
and a separate transition between red and blue. The controller zoom case
also checks the temporary pair during presentation and dismissal.
For a visual check, open a menu from a prominent tinted glass button over
a contrasting background. Watch the entire expanding surface lose its hue,
then dismiss and check that the hue returns across the collapsing surface.
Repeat with a tap outside during expansion. Check for an isolated colored
circle and verify the button's original appearance after each dismissal.

## 2026-12-23 Navigation glass and scroll pockets

ScrollEdgeEffectsTests passed 223 checks in the app's NXKit build and 218
in the canonical tree. The new raster test draws alternating black and
white pixels and checks contrast inside a navigation item, outside its
curved outline and after hiding or translating the glass. For device review,
scroll detailed covers under each side of the bar and compare the center
of a glass button with the adjacent title band while pressing the button.

## 2026-12-23 Status bar tap

UIKitNavigationTests drives UIWindow::handleStatusBarTap and advances the
real scroll timer. Checks include a collapsed large title and search bar,
delegate veto and completion, cancellation, and routing through tabs.
On an iPhone, scroll Catalog until both rows disappear, tap the status
bar and confirm both rows and the first item return. Repeat during
deceleration and interrupt the return with a drag.

## 2026-12-23 Repeated tab taps

UIKitNavigationTests checks programmatic reselection, pop without
scrolling, then scroll-to-top on a second activation. UIKitTabTests
routes touches with a vetoing and an accepting delegate. For device
review, scroll Catalog, open details, tap Catalog twice and check the
preserved position after the first tap and expanded rows after the second.

## 2026-12-23 Status bar touch filtering

LayoutPassTests passed in both framework trees. The guard accepts a
system-only request, rejects a request during an app touch and immediately
after release, then accepts a fresh status bar contact. For device review,
scroll Catalog down and tap the upper edges of both navigation items.
Check that the button acts alone, then tap the clock to reveal the first row.

## 2026-12-23 Manga details row interaction

The macOS build and model tests passed. A standalone check linked against
the app verified non-chapter rejection in reading and download modes,
reader availability, and chapter eligibility for downloads. The app smoke
path now checks the highlight and selection delegates across description,
chapter and comment sections. For touch review, tap the translator heading,
a translator, a tag, a similar title and a chapter, then verify Select All
in download mode.

## Comments and authenticated API requests, 2026-12-23

Anonymous GETs returned HTTP 404 for v2 comments and HTTP 200 for v3.
The app parser read 20 title comments for title 2060, six replies for comment
21570326 and an empty page for chapter 211773. No live writes were performed.

The macOS build, scripts/test.sh and CatalogStartupTests passed. The injected
transport verified bearer headers before profile restoration, guest reads,
guest write rejection, vote and purchase bodies, duplicate purchase blocking,
rejection, success with profile refresh and HTTP 401 session expiry.

The signed RelWithDebInfo iOS build installed and launched on the paired iPhone.
Device verification covered launch only.

## Alert controller, 2026-12-23

The NXKit reference comparison ran on iPhone 17 Pro simulator, iOS 27.0 (24A434). It covered alert and sheet dismissal, preferred actions, the long-title stack, dark appearance and text fields above the software keyboard. These were isolated Demo scenarios. No credentials or payment were submitted.

The signed RelWithDebInfo ReManga iOS build installed and launched on the paired iPhone. Device verification covered launch only.

## Glass transitions, 2026-12-23

The NXKit comparison app on iPhone 17 Pro simulator, iOS 27.0 (24A434),
retained stripe detail under the alert during entry and exit. Native effect-only
probes with and without interaction kept the content visible. The alert and
glass raster suites passed. Touch captures showed Continue dismissing the
alert and outside taps dismissing only the sheet.

## Glass foreground blending, 2026-12-23

On iPhone 17 Pro simulator (iOS 27.0, 24A434), the SDK alert's destructive
text matched native RGB (255,104,107) in dark appearance and measured
(233,40,44) against (233,40,45) in light appearance. The dark message
matched (109,109,109). See NXKit AlertComparison modes 17–19.

## Feedback generators and alert drags, 2026-12-24

The signed iOS build linked the native feedback backend and launched on
the paired iPhone. NXKit headless touch tests passed for horizontal and
stacked alerts, including callback identity and selection tick counts.
All 1,497 UIButton cases passed. A macOS SDL virtual gamepad received
selection, impact, notification and canvas pulses. Physical haptic strength,
spatial placement, Android and Switch motors were not tested.

## Alert reentry and menu feedback, 2026-12-24

The main and pinned SDK suites verified one tick on reentry, movement
between menu actions, silent disabled rows and release without an extra
tick. Button tests passed in both builds (1,498 and 1,506 cases). The
pinned alert suite also exposed a null trait collection during two-field
layout before attachment. Both suites passed with a layer-scale fallback.
Physical haptic strength was not measured.

### 2026-12-24 — Alert panel tracking and silent menus

Both SDKs passed routed touch checks for semantic foreground, header entry, cancellation, gap entry, dimmer exclusion and single dispatch. Button tests passed 1,498 cases in NXKit and 1,506 in the pinned SDK. The pinned opening-frame timing check required a rerun. The reference simulator timed out during boot, so exact held-state colors and physical haptic feel are unverified.

The signed RelWithDebInfo iOS build with panel tracking, semantic titles and silent menu opening installed and launched on the paired iPhone. Device interaction was not exercised.

### Navigation rubber-banding — 2026-12-24

UIKitNavigationTests passed in both SDKs. Routed drags checked title and search together, each alone and inline-only navigation during pull, rebound and settlement. The glass transform probe now uses fixed red for its fixed RGB threshold. The signed RelWithDebInfo iOS build installed and launched on the paired iPhone. No on-device gesture or side-by-side UIKit capture was performed.

### Scroll position during resize — 2026-12-24

Collection, navigation and scroll physics tests passed in both SDKs. The navigation fixture kept item 123 at 58% clipping across a 402 × 874 to 874 × 402 resize with collapsed search and title. Pinned list/search tests also passed. The signed RelWithDebInfo build installed and launched on the paired iPhone. Physical rotation was not observed.

## Text editing · 24 December 2026

The signed iPhoneOS build used the patched SDK working tree after `19cb156`.
The SDK collection and text-input tests, list and search suite, and 1,506
button checks passed. The canonical Demo/InputComparison harness compared
the native and NXKit controls on iPhone 17 Pro, iOS 27.0 (24A434). Both
selected UTF-16 offsets 6–11 for “bravo” and extended to 6–19. The keyboard
trackpad moved to offset 3 and typing advanced to 4. The overlay test
cancelled a field draft and confirmed a multiline draft. These measurements
cover the Demo controls. ReManga device interactions need separate verification.

The final signed ReManga update installed and launched on the paired iPhone.
The final multiline handle drag on the simulator ended at 6–14 in both apps.
The canonical Android debug APK built offline with the installed SDK resource
compiler. Switch verification was limited to a devkitA64 syntax check.

### 2026-12-24 · Selection regression checks

The canonical InputComparison probe on iPhone 17 Pro, iOS 27.0 (24A434)
compared the native and NXKit loupe, overflow tap and swipe. Pixel checks
detected handles outside the field's leading edge and the view's top edge.
A focused triple tap selected 0–25 and 0–75 in the two sample editors.
After moving keyboard activation to the next main-loop turn, the same full
ranges appeared from a cold start. The signed ReManga build installed and
launched on the paired iPhone. Gesture checks were performed in the simulator.

### 2026-12-24 · Writing Tools handle tracking

The iPhone 17 Pro simulator on iOS 27.0 (24A434) exercised the real selection
gesture and keyboard client with simulated Writing Tools lifecycle and stale
selection callbacks. The test compares the handle position and keyboard
range after release. Keyboard, menu and triple-tap regressions passed, along
with Core collection and text tests, list and search tests, and 1,506 button
cases. The signed build installed and launched on the paired iPhone. No live
Apple Intelligence rewrite was performed.

### 2026-12-24 · Keyboard dismissal and editor visibility

Core regressions in both SDK trees cover empty trailing lines, emoji, CRLF,
nested scroll offsets, disabled scrolling and unreachable positions. On
iPhone 17 Pro simulator, iOS 27.0 (24A434), the InputComparison fixture
verified default, on-drag and interactive dismissal. In a continuous
down-and-back drag the keyboard rested at y=546, followed the finger to
y=750 and returned to 546. The maximum measured difference from the expected
edge was four points in 190 samples. These measurements used the SDK Demo.

### 2026-12-24 · Manga details comment touch area

Model tests and the simulator and signed iOS builds passed. On iPhone 17
Pro simulator, iOS 27.0 (24A434), launch with `--capture=comment-input`.
The isolated production comment cell passed nine hit tests per state
(empty, single line, three lines, cleared) and Send hit testing with nonempty
drafts. A center tap through SDL focused the editor and opened the keyboard.
The signed app installed and launched on the paired iPhone 15 Pro Max.
The live manga details screen was not exercised on the physical phone.

## 2026-12-24 — Navigation input during slides

A temporary native iPhone 17 Pro simulator probe (iOS 27.0, 24A434)
sampled UIWindow hit testing at x = 50, 150, 250 and 350 pt every 30 ms.
Throughout push and pop the same destination buttons won at their final
positions, including when still covered. This sampled hit testing directly.

Both NXKit checkouts passed InteractiveNavigationTests, including a routed
scroll starting during push, pop, committed swipe and cancelled swipe, then
continuing after completion. Canonical UIKitNavigationTests passed. The app
checkout's UIKitNavigationTests failed the search placeholder raster and
search field action checks. Both failures reproduced with the original
navigation controller linked into a separate baseline executable.

The signed final-coordinate build installed and launched on the paired iPhone.
Physical touch behavior was not manually verified on the phone.

## 2026-12-24 — Sustained rendering and idle power

Physical iPhone 15 Pro Max, iOS 27.3 (24C65), 430 × 932 pt at 3×,
Low Power Mode off, connected to power. RelWithDebInfo with NXKit's
opt-in frame metrics and console export. The native Time Profiler sample
of stationary Catalog was short (about 10 s). Most sampled NXKit stacks
were in event handling and window geometry, with little rendering.

On the first Catalog title in `--capture=details`, measure seconds 5–45
relative to the first CPU row, excluding initial navigation and loading.
Both runs had 184 traversed layers per drawn frame and nominal thermal state.

| Stationary Details | Original | 10 Hz experiment (reverted) |
| --- | ---: | ---: |
| Drawn frames over 40 s | 1,200 | 400 |
| Summed GPU command time per second | 272.9 ms | 97.8 ms |
| Frame wall time per second including waits and idle ticks | 223.7 ms | 86.2 ms |
| Layout and render time per second | 118.5 ms | 46.3 ms |

These timings are proxies for work, not watts or temperature. Random blob
motion, live network responses and device clocks vary. In a separate
`--capture=reader-page` sample, the Reader drew 150 frames over seconds
5–45 and none in the last 12 s. The Details background was detached.
Ten repeated animated Catalog → Details → Catalog cycles with an animated
half-viewport scroll released the Details controller after every pop.
Catalog submitted no frames over seconds 34–45 in that baseline replay.
The app model tests passed.

In the revised build the same ten controllers were released. A temporary
display-link replay then scrolled Catalog for 90 s at a requested 120 Hz
between offsets 150 and 1050 pt (four-second cosine period, same rows).
The following steady windows use seconds since the first CPU sample.
FPS uses distinct nonzero successful Metal presentation timestamps.
GPU and drawable acquisition columns show median milliseconds per frame.

| Window | FPS | GPU | Acquire |
| --- | ---: | ---: | ---: |
| 38–58 | 119.97 | 5.27 | 0.57 |
| 58–78 | 119.97 | 5.30 | 0.57 |
| 78–98 | 119.97 | 6.28 | 0.58 |
| 98–118 | 115.47 | 8.86 | 4.41 |
| 118–126 | 103.33 | 9.29 | 5.10 |

iOS reported fair at 57.56 s and serious at 82.55 s. Median layout stayed
below 0.05 ms. Footprint stayed near 570.5 MB from 60 through 120 s.
No draws occurred at 128–137 s. Sustained scrolling still exceeds the
8.33 ms GPU budget under thermal pressure. This run does not isolate a
specific shader, measure touch latency or establish time to throttle from
a cold device. It followed other workloads. The signed final build without
the temporary replay installed and launched on the iPhone.

## 2026-12-24 — Restore visible Manga Details gradient cadence

The 10 Hz experiment caused visible jitter and was reverted. On the same
iPhone 15 Pro Max, using distinct successful Metal presentations during
seconds 5–45 of the Details capture, the restored build delivered 29.99 FPS.
Median, p95 and longest frame gaps were 33.34, 41.68 and 45.84 ms, matching
the pre-experiment values. The capped build measured 100.02, 108.36 and
108.36 ms. The restored run reported serious thermal state at 30 s. These
are pacing measurements, not a visual flicker test. Signed iOS build and
model tests passed. Installed on the paired phone.

## 2026-12-24 — Catalog focus while the navigation bar collapses

On iPhone 15 Pro Max, iOS 27.3 (24C65), RelWithDebInfo, 120 Hz, Low
Power Mode off, a temporary replay tapped the actual Catalog field through
SDL for 100 ms four times at three-second intervals. Each search was
active before dismissal. The samples below count distinct successful
Metal presentations of frames submitted in the first 500 ms after native
keyboard activation began. Times are relative to that activation call,
not finger-down. The initial benchmark started at fair thermal state.
These are individual runs with variable system keyboard and GPU delays.

| Focus | Visible frames before / after | First present ms before / after | Last present ms before / after |
| --- | ---: | ---: | ---: |
| First | 5 / 17 | 203 / 216 | 257 / 421 |
| Second | 11 / 17 | 135 / 136 | 260 / 336 |
| Third | 13 / 20 | 116 / 112 | 261 / 312 |
| Fourth | 13 / 18 | 111 / 112 | 265 / 329 |

The first native responder call took 66 / 64 ms and the first Metal
submission 17.5 / 17.5 ms. The benefit is smoother visible motion after
the main thread unblocks. End-to-end focus latency did not improve.
Median GPU time during the revised collapse was 9.3–10.2 ms across runs,
still above 8.33 ms. The live reduced-density experiment was discarded.
Temporary diagnostics and the replay were removed for the final build.

UIKitNavigationTests, interactive navigation and collection/list/search
suites passed in both checkouts. Canonical UIKitCoreCollectionTests and
ReMangaModelTests passed. The standalone SDK has a simpler search controller
without the app checkout's integrated collapse. Its tests cover the shared
clock and input changes.

## Reader chapter controls · 24 December 2026

On the paired iPhone, temporary SDL touch probes in the reader moved from chapter 1 to 2 and back. The title opened the chapter menu at its maximum offset of 9,034 points with chapter 1 at the end. Selecting chapter 2 updated the title. The probes were removed for the shipping build. ReManga model tests passed.

## Reader comments sheet · 24 December 2026

On the paired iPhone, a temporary reader-comments probe focused the editor
and measured its lower edge in window coordinates. With the docked keyboard
at y=585, the editor ended at y=572.48 (medium) and y=572 (large).
The medium sheet grew from 503.84 to 816.84 points and returned to 503.84
on resignation. Large stayed at 873. Its bottom-left radius matched the
55-point window radius. The probe was removed. These are settled geometry
checks, not a frame-by-frame comparison with native UIKit. Both checkouts
passed the Core and UIKit sheet tests. ReManga model tests passed.

## Reader comments performance · 24 December 2026

XCUITest on iPhone 17 Pro simulator, iOS 27.0 (24A434), drove the native keyboard dismissal pan. A drag stopping at y=515.7 left the keyboard at y=546. A longer drag moved its top to y=760.33. The composer bottom moved from 538.32 to 752.65 and the medium sheet height from 763.68 to 549.35. Release dismissed the keyboard. Reverse movement was tested with synthetic keyboard guide samples in both sheet suites.

A temporary SDL touch replay on a 430 × 932 point, 120 Hz iPhone running iOS 27.3 (24C65) opened reader comments, dragged up through medium to large and scrolled the list. Median scrolling layout fell from 0.61 ms to 0.09 ms. The two optimized runs measured 61 and 63 FPS during expansion and 75 and 74.5 FPS while scrolling, versus 61 and 73 initially. The first 380 ms of presentation averaged 61–62 FPS across all three runs. Idle frames after presentation are excluded. Baseline thermal state was nominal and both follow-up runs reported serious. GPU time remained the largest cost. Measurements preceded the final reply-expansion guard. The harness and temporary frame export interval were removed.

## Reader comments live glass · 24 December 2026

A temporary SDL touch replay on a 430 × 932 point iPhone at 120 Hz running iOS 27.3 (24C65) used presentation timestamps for the first 380 ms of entry, expansion and scrolling. Low Power Mode was off. The two optimized runs and the recompiled control reported fair thermal state. The live feed and resulting scroll offsets varied between launches.

| Phase | Control FPS | Optimized FPS | Control median GPU ms | Optimized median GPU ms |
| --- | ---: | ---: | ---: | ---: |
| Presentation | 62.7 | 80.0 / 81.8 | 19.47 | 14.00 / 13.34 |
| Medium to large | 61.5 | 71.4 / 71.7 | 19.54 | 19.58 / 17.58 |
| Scroll | 74.6 | 85.4 / 84.1 | 13.90 | 12.40 / 12.32 |

GlassTintMatrix rendered light and dark 1152 × 2112 fixtures with large, tinted and clear glass over the demo photo. Sharing and lighting alone matched byte for byte. Direct backdrop filtering changed 33 channel values per fixture by one step, with no larger difference. The replay and shortened metrics interval were removed before the normal device build.

## Comments sheet GPU sampling · 24 December 2026

Sampled Metal stages every ninth frame during the comments expansion on the same 120 Hz iPhone. The main glass pass grew from 3.22 ms at 0.14 s to 4.90 ms at 0.67 s in the original run (serious thermal state). A shader-only experiment measured 4.90 ms at 0.63 s (fair) and was discarded. With the new atlas sampling, the pass measured 4.03 ms at 0.63 s (fair). That frame had 130 passes versus 127 originally. The other fragment stages still totaled about 9.6 ms, including the reader underneath, blur reductions, compositing and foreground controls. Stage totals are diagnostic and can overlap.

Two runs without Metal pass counters measured 73.75 and 68.41 FPS over the one-second gesture, at nominal and fair thermal states. The previous 71–72 FPS falls inside that range. The live feed and offsets varied. The device replay preceded the equivalent change from computing packed bounds by formula to accumulating emitted tile rectangles.

GlassTintMatrix used the previous light and dark 1152 × 2112 fixtures. An experiment removing per-level intermediates changed pixels substantially and was reverted. NativeGlassBlurTests covers native versus generic atlas sampling with and without the first tile. Temporary SDL replay and counter sampling changes were removed.

## Reader control compositing · 24 December 2026

On the 120 Hz iPhone, the original renderer issued 130 passes in a sampled expansion frame, including four 4× MSAA passes over a 1290 × 2796 target. Moving paths to the raster atlas measured 44 FPS during the drag and was discarded. The phone disconnected before the revised renderer could be installed.

Compared MetalGlassStressPerformance on Mac at 3× in original, revised, revised, original order. Each run had four 60-frame passes, discarding the first for warmup. Median total frame times including GPU completion were 12.91 and 11.85 ms originally, 10.74 and 11.30 ms revised. The scrolling subsets measured 14.25 and 12.61 ms originally, 11.18 and 11.78 ms revised. These are unpaced stress timings, not iPhone presentation FPS.

Separate 12-frame runs compared RGBA readbacks at frames 0, 5 and 10. All three matched byte for byte. Both 3× light and dark GlassTintMatrix renders also matched exactly. The high-contrast raster stripe test matched at half and eighth density. Deep blur on near-uniform stripes differed by at most one 8-bit channel value. Temporary readback, swipe playback and GPU diagnostics were removed.

### iPhone 15 Pro Max follow-up · 24 December 2026

Three replays after reconnection on iOS 27.3 (24C65), 120 Hz, Low Power Mode off, fair thermal state. Rates use presented frames during the first 380 ms of entry and the one-second expansion and scroll gestures. The live feed and offsets varied, particularly in the third run.

| Phase | Run 1 FPS | Run 2 FPS | Run 3 FPS | Median FPS |
| --- | ---: | ---: | ---: | ---: |
| Entry | 93.31 | 96.50 | 95.43 | 95.43 |
| Medium to large | 77.93 | 78.29 | 77.27 | 77.93 |
| Scroll | 90.87 | 81.34 | 87.71 | 87.71 |

A separate Metal stage trace counted 102 passes during expansion and 97 on reaching large, down from 130 and 125 in the previous trace. The sheet material still rose from 2.69 ms to 4.31 ms over 0.11–0.71 s. Four screen-sized 4× MSAA passes totaled 2.30 ms of fragment work at 0.71 s. The previous trace reported nominal thermal state. The updated build remains below 120 FPS. Both temporary source edits were verified restored by hash, then the signed normal build was installed and launched.

## Reader comment editing and page sizing · 24 December 2026

On iPhone 15 Pro Max, iOS 27.3 (24C65), a temporary reader-comments capture
tested 1,030 points inside the field. All resolved to the editor or send button.
SDL taps at the placeholder and two points from the top and bottom each focused
the previously unfocused editor. Each tap was followed by resigning focus.

With the keyboard open, inserting text, wrapping words and inserting newlines
produced field heights of 44, 62, 80 and 90 points. Vertical padding stayed at
13 points. Longer drafts scrolled within the field. Deleting to one line
restored 44 points and zero offset. No comment was submitted.

To repeat manually, open reader comments at the medium detent. Tap the hint
and both edges separately, dismissing the keyboard between taps. Type across
several wraps, press Return, then delete back to an empty field. Verify that
the last line stays visible and the field stays above the keyboard. Rotate the
reader midway through a page in both directions and check adjacent page edges
with newly loaded and cached images.

The on-device resize check temporarily detached the reader collection from
its portrait presentation and resized it with a loaded page. Cell and image
frames both measured 430 × 1038, 814 × 1965 (932-wide viewport with 59-point
test insets on each side), 360 × 869 and 430 × 1038 points. Every height
matched the rounded image aspect ratio. This simulated geometry check did
not exercise system rotation or automatic landscape inset delivery. Temporary
capture instrumentation was removed before the final build.

## Collection list swipe actions · 25 December 2026

Xcode 27.1 (27A9269), iPhone 18 Pro Max simulator, iOS 27.3 (24C5049d),
light appearance, portrait 440 × 956 points at 3×. ReManga used the
bundled NXKit working tree after `7fbd564`, the local
`ios-component-parity-simulator` Skia archives and runtime Metal shaders.
`UIKIT_BUILD_NXKIT` stayed off. The simulator build passed with the comparison
option on, then built, passed signature verification and launched with it off.
`scripts/test.sh` passed. The NXKit `CollectionListSearchTests.cpp` executable
was built with the simulator libraries and run via `simctl spawn`. It passed
including delayed completion, second action taps, editing, forced RTL,
cancellation and changing an open row from 44 to 160 points and back.
The follow-up suite verified that the action strip is behind the content,
clips immediately on reversal and rejects a hit on the covered second
button. A visible second button still receives its tap. The regular
simulator build was reinstalled after the follow-up recordings.

The [reference and replay instructions](../ThirdParty/NXKit/Demo/SwipeComparison/README.md)
use XCTest drags on the same six-row fixture in each app. The first
implementation let a paused drag finish growing the button over the row.
The revised springs track how much of each slot is exposed, then settle
after release. UIKit and NXKit put the symbol inline on a 44-point row
and above its title on the 64-, 100- and 160-point rows. Text-only
controls measured about 36, 56, 80 and 80 points high respectively.

| Paired release samples | Visible marker pairs | Mean absolute horizontal travel difference | Maximum |
| --- | ---: | ---: | ---: |
| [Text](verification/swipe/comparison.png) · [CSV](verification/swipe/frames.csv) | 203 | 1.03 pt | 6.0 pt |
| [Symbol variant](verification/swipe/symbols/comparison.png) · [CSV](verification/swipe/symbols/frames.csv) | 213 | 1.59 pt | 14.0 pt |

The leading two-action case uses text in both runs. The first 550 ms after
motion resumes are paired by nearest recorded frame within 35 ms. This
allows repeated frames. Row travel excludes full-swipe samples after the
marker leaves the screen. Across both variants the mean row travel
difference was 1.32 pt, previously 1.22 pt. The largest discrepancy was
early in the 44-point symbol reveal. The recordings have different frame
intervals and first visible motion can occur at different displacements.

The same measurement script processed the earlier [text](verification/swipe/before/frames.csv)
and [symbol](verification/swipe/before/symbols/frames.csv) movies and the new
recordings. The following mean absolute differences cover the first 300 ms
of each phase. Expansion starts when the red bounding box crosses 270 pt.
The crossing time is interpolated between recorded frames. This interval
excludes the later return after the handler rejects the full swipe.

| Metric | Earlier | Revised | Earlier / revised pairs |
| --- | ---: | ---: | ---: |
| Full-swipe button width | 15.27 pt | 2.47 pt | 59 / 68 |
| Second button visible width | 7.13 pt | 2.71 pt | 60 / 56 |
| Second button visible height | 9.80 pt | 4.02 pt | 60 / 56 |

Across reveal and closure, the maximum blue extent beyond the moving
row edge fell from 62.5 pt to 1.5 pt. UIKit measured up to 2 pt with the
same downsampled color test. Video edges are approximate. The [3× glyph
crops](verification/swipe/symbols/glyphs.png) show the trash symbol within
1 pt of UIKit in both dimensions near 400 ms at all four heights. The
[earlier glyphs](verification/swipe/before/symbols/glyphs.png) were up to
3.66 pt larger. Caption rendering and failed-action return timing still
differ. These recordings do not establish input latency or device performance.

[History replay](verification/swipe/history.png) used `--capture=history-swipe`
in an isolated app directory. A tap on “Удалить” removed ID 1. A full
swipe removed the now-first, taller ID 2. Reading back the saved
`library.json` returned only ID 3. No live library was used. Native
ReManga History visual parity, dark appearance, hardware feedback,
other platforms and automatic locale-driven RTL remain unverified.

### iPhone installation · 25 December 2026

`scripts/build.sh ios` built the current swipe changes for arm64 with the
iPhoneOS 27.1 SDK and the `ios-rotation-validation` Skia archives. Both
`REMANGA_SWIPE_COMPARISON` and `UIKIT_BUILD_NXKIT` were off. The signed
`build/ios/RelWithDebInfo-iphoneos/ReManga.app` passed strict signature
verification. CoreDevice updated `ru.xitrix.remanga.nxkit` in place on
iPhone Pro XITRIX (iPhone 15 Pro Max) and launched it. The running process
matched the newly installed bundle. That first installation followed
simulator testing. No live History entries were modified during deployment.

### History swipe pacing

On 25 December 2026, an isolated SwipeTrace app on iPhone 15 Pro Max,
iOS 27.3 (24C65), replayed four trailing swipes through SDL on the
`history-swipe` fixture. Each cycle dragged 330 pt over 850 ms, held for
250 ms, returned to 80 pt over 750 ms, lifted at 2 s and tapped outside at
2.66 s. Each run used the same sample data. The frame intervals below
come from Metal drawable presentation times.

| Phase in each 3.4 s cycle | Original median | Updated median | Updated p95 with bundled shaders |
|---|---:|---:|---:|
| Reveal (0.12–0.73 s) | 8.34 ms | 8.34 ms | 8.34 ms |
| Reverse (1.31–1.80 s) | 8.34 ms | 8.34 ms | 8.34 ms |
| Settle open (2.03–2.40 s) | 33.34 ms | 8.34 ms | 8.34 ms |
| Dismiss (2.72–3.05 s) | 33.34 ms | 8.34 ms | 8.34 ms |

[Row offsets around disarm](verification/swipe/disarm.csv) use frame zero
for the first frame with the action disarmed. The first step fell from
170.25–172.22 pt to 4.55–5.19 pt. The largest subsequent step in the
reverse window was 25.42 pt. Median swipe layouts per presented frame
fell from two during drag and five during settlement to one in both.

Without the temporary row hook, the updated build spent up to 87.31 ms
in CPU submission during the first replay as Metal compilation counters
increased. A repeat without bundling also benefited from warm driver
caches. With the verified 44 libraries and 32 pipeline descriptions,
Metal prepared 32 pipelines from the bundled archive. Both runtime
compile counters stayed at zero and the longest CPU submission during
the four cycles was 2.74 ms. This measures neither GPU execution nor a
controlled cold driver cache. The phase windows exclude initial gesture
recognition and stationary holds. Manual touch latency, feedback and
coverage of other screens or library content remain unmeasured.

`scripts/test.sh` and the simulator collection list regression suite
passed, including disarm, rearm and immediate release. The temporary app
was removed. A normal `scripts/build.sh ios` build with comparison off
and Metal cache on AUTO embedded the offline archive and passed strict
signature verification. CoreDevice installed it in place and the new
process remained running past the profiling interval.

### Swipe separators · 25 December 2026

The iPhone 18 Pro Max simulator replay swiped the taller middle History
row by 100 pt, let the action settle open, then tapped the content.
Both lines disappeared while open. The [before](verification/swipe/separators/before.png)
and [closed](verification/swipe/separators/closed.png) crops matched
byte for byte. The collection tests cover the first, middle and last
rows, switching between adjacent rows, cancelling and entering editing.
`scripts/test.sh` passed. A fresh isolated iPhone 15 Pro Max replay
produced 42 Metal libraries and 31 pipeline descriptions for this revision.
The earlier timing table predates this change.
After removing the replay hooks, the simulator suite passed again.
The signed iPhone build with comparison disabled was installed in place
and its running executable matched the new installation path.

### Native resolution navigation

On 25 December 2026 an isolated ReManga replay on iPhone 15 Pro Max,
iOS 27.3 (24C65), used a 430 × 932 pt viewport at 3×, 120 Hz maximum,
Low Power Mode off. The replay used the real Catalog and Details
controllers with 30 local titles, one cover and fixed HTTP responses.
Each run pushed the same Details controller ten times. Even cycles
used a standard pop. Odd cycles injected a 600 ms edge drag through SDL
and released to commit. Each return restored the original one-page stack.
The test excludes network, a signed-in library and physical touch latency.

The [cycle measurements](verification/navigation/cycles.csv) separate the
initial runs (`base`, `native`) from a repeat of the original renderer
(`baseline-warm`) and the native renderer with offline pipelines (`bundled`).
For steady-state rates, pool successive positive Metal drawable
`presentedTime` intervals within each phase of cycles 2–9. Exclude gaps
between phases. CPU submission and drawable acquisition are separate.
GPU duration uses completed Graphite command buffers. The measurements
can overlap, so adding them would double count time.

| Phase | Original repeat fps | Native bundled fps | Native interval p95 | Native GPU median / p95 |
|---|---:|---:|---:|---:|
| Push | 117.0 | 118.3 | 8.34 ms | 4.97 / 8.65 ms |
| Pop | 117.1 | 118.9 | 8.34 ms | 5.38 / 9.20 ms |
| Interactive drag | 119.5 | 116.6 | 8.34 ms | 4.36 / 6.03 ms |
| Release | 119.0 | 120.0 | 8.34 ms | 4.79 / 6.76 ms |

Both runs reported nominal thermal state. The original repeat still
compiled two libraries and one pipeline during cycles 2–9. The initial
native run after warmup measured 120.0, 119.2, 118.2 and 120.0 fps
respectively. The small differences between runs do not establish a
speedup. The longest interval in the final measured windows was 20.84 ms.

On the first push without a matching bundle, the longest CPU submission
was 487.00 ms while new libraries and pipelines compiled. The new bundle
prepared 65 pipelines from 88 libraries and increased the uncompressed
shader payload from 10.15 to 25.19 MiB. With the writable NXKit archive
excluded, navigation and History reported zero runtime library or
pipeline compilations. The OS driver cache was not cleared. Peak CPU
submission in the first push was 12.37 ms. Its first two drawable
timestamps were zero, and the longest subsequent interval was 25.01 ms.
First layout took 29.07 ms including 9.98 ms in ten collection sizing
calls. This is the next CPU investigation, especially whether fitting
work can be reused when the cell mounts with unchanged content, width
and traits. Subsequent push layout p95 was 0.17 ms in cycles 2–9.

A separate [Metal counter run](verification/navigation/sampled-passes.csv)
sampled every 120th frame. In 20 active frames there were 6–10 passes
per frame targeting 1290 × 2796 and none targeting the old 645 × 1398
page size. On nine push samples the native-size passes averaged 2.69 ms
of summed fragment work. The target size alone does not establish how
many pixels a pass touched. A follow-up should check redundant texture
copies and blends under the moving cards while preserving rounded clips
and the backdrop sampled by glass.

The 3× raster test failed for both moving pages on the old interactive
path. It passed for push, pop and interactive back after the change,
including live updates and cancellation. The simulator navigation
and interactive suites and `scripts/test.sh` passed. The simulator Skia
archive lacks the PNG encoder, so the interactive test executable omitted
the optional screenshot export block. The test assertions for normal
runs were unchanged.

The temporary test app was removed. The regular arm64 build from
`scripts/build.sh ios` had replay hooks removed, comparison disabled
and the same compiled Metal payload as the final replay. Strict signing
verification passed. CoreDevice updated ReManga in place and the launched
process matched the installed bundle path.

## Reader page strips · 25 December 2026

Three iPhone crash reports from the same build symbolicated to
`UICollectionViewFlowLayout::prepareLayout` during the reader's initial
`applyModels`. Chapter 1 of **Нуб максимального уровня** (526597) has
36 images. Images 7 and 14 measure 931 × 1. At a width of 430 points
the old calculation rounded both heights to zero, triggering the flow
layout size check.

On iPhone 15 Pro Max, an isolated guest build opened the live chapter
twice, first on a fresh install and again after relaunch. Both runs
checked that the 36 image frames and next-chapter control were contiguous
with positive finite heights. The reader scrolled to images 1, 7, 14 and
36 and confirmed decoding at each stop. Both strips measured ⅓ point
at 3×. The test entered the reader directly and used separate app storage.
It did not exercise account history, offline reading or other platforms.

`scripts/test.sh` passed, including page order, strip heights at 1×, 2×
and 3×, half-point ties and normal page rounding.

The temporary app was removed. `scripts/build.sh ios` rebuilt the regular
app without the reader probe. Strict code signing verification passed and
CoreDevice installed the update in place. The first launch request was
blocked by the iPhone lock screen.

## Collection data source changes · 25 December 2026

[Open the frame viewer](verification/updates/index.html) or inspect the
[323 paired samples](verification/updates/frames.csv). The UIKit app
builds independently with the Interaction scheme. The reproduction steps
are in [Demo/SwipeComparison](../ThirdParty/NXKit/Demo/SwipeComparison/README.md#collection-data-source-updates).

The iPhone 18 Pro Max simulator ran iOS 27.3 (24C5049d), light appearance,
440 × 956 points at 3×. Both lists started at the same offset and used
matching markers and heights. UIKit used direct collection operations.
NXKit used snapshots. A square marks the update frame. The script pairs
each UIKit frame with the closest NXKit frame within 12 ms for up to
450 ms. The figures below use observable pairs in the first 300 ms.

| Change | Pairs | Mean absolute difference |
| --- | ---: | ---: |
| Insert | 18 | 3.17 pt |
| Delete | 18 | 0.22 pt |
| Move | 19 | 0.63 pt |
| Reload with replacement | 19 | 0.53 / 255 |
| Reconfigure height | 18 | 0.17 pt |
| Mixed batch | 18 | 0.11 pt |
| Insert section | 18 | 0.25 pt |
| Move section | 17 | 0.32 pt |
| Reload section | 19 | 1.00 / 255 |
| Delete section | 18 | 0.67 / 255 |
| Tap Delete | 19 | 0.37 pt |
| Full swipe | 18 | 0.67 pt |

Point values measure one marker's vertical center. Stationary fades
measure marker contrast. Insert had the largest discrepancy, up to 8 pt
during the first few samples. At 183 ms the tap action still showed a
one-point strip of red in UIKit and none in NXKit. Recordings can skip
or repeat samples. Incomplete runs were repeated, including one with only
three tap pairs. These are geometry measurements, not device frame rates.

The [History replay](verification/updates/history.png) shows tap deletion
in the first two rows and full swipe in the last two. The short and
wrapping rows close without revealing the outgoing content again. XCTest
checked separate fixture storage and found only entry 3 after both actions.

The simulator collection and list suites passed, including nested changes,
interruptions, delayed reuse, long moves, selection and focus. Model tests
passed with `scripts/test.sh`. Both standard simulator and iPhone builds
passed with comparison scenes and UIKIT_BUILD_NXKIT disabled. The signed
arm64 app was updated in place on iPhone 15 Pro Max and its launched
process matched the installed path. On-device verification was limited
to installation and launch. No personal History entries were used.

## Chapters download controls · 25 December 2026

On the iPhone 18 Pro Max simulator with iOS 27.3 in light mode, a temporary
UIKit reference reproduced the Swift menu's mini buttons, two flexible
spacers and 8 pt spacing. CADisplayLink samples of its presentation layers
showed a 105 pt Download button moving from x 0 to 303 within the 408 pt
stack. At 103 ms its leading edge was at 66 pt and the edit controls had
opacity 0.22. At 203 ms these values were 229 pt and 0.75. The edit
controls collapsed at the leading margin and the sort controls at the
trailing margin. These measurements were used only for verification.

XCTest launched the port with `--capture=chapters` and tapped Скачать,
Отмена, Скачать, Выбрать всё and Отмена on Поднятие уровня в одиночку.
The [frame sheet](verification/updates/chapters.png) shows selected frames
in chronological order down each column. The left column enters selection,
the right cancels. Video review confirmed intermediate positions, fades
and foreground and fill changes in each direction. The native sample
isolated the stack. It did not reproduce the entire Details screen.

The UIControl and collection suites passed. All 1,511 UIButton cases passed
with the optional gallery export entry point excluded from the simulator
test executable because its Skia library lacks the PNG encoder.
`scripts/test.sh`, `scripts/build.sh simulator` and `scripts/build.sh ios`
passed. This change was verified in the simulator only.

## Chapter sort tint · 25 December 2026

XCTest opened and dismissed the reader for chapters 36 and 0 of
Поднятие уровня в одиночку, switching sort direction between visits.
Both visits stopped at the paid chapter screen. The isolated Chapters
fixture used green (#34C759) on an iPhone 18 Pro Max simulator with
iOS 27.3 in light mode. The [icon crops](verification/updates/sort-tint.png)
show the original build on the left and the fixed build on the right
after dismissal. Both active icons changed from green to blue on the
original build. Both stayed green after the fix. The secondary icon
stayed gray. The background gradient changes over time.

The new UIButton regression failed on the original library for reattachment
and live parent tint changes. All 1,512 button cases passed after the fix
with the optional PNG gallery exporter omitted as above. Model tests,
simulator and iPhoneOS builds passed. No physical device test was run.

## Manga Details glass actions · 25 December 2026

On the iPhone 18 Pro Max simulator with iOS 27.3, a native UIKit probe
compared automatic, explicit pop-up and suppressed indicators with and
without checked actions. A second probe placed two 50-point prominent
glass buttons 8 points apart in one glass group. XCTest held Bookmark,
dismissed its menu and held Play. UIKit showed about 0.4 seconds of
Bookmark press feedback before opening the menu.

The [comparison](verification/updates/bookmark.png) shows the original
and corrected port side by side for empty and filled bookmarks in the
first two rows. The last two rows compare the UIKit probe on gray with
Manga Details on the right, first pressing Bookmark and then Play.
The port used Поднятие уровня в одиночку with two test categories in
an isolated simulator app. No account data was changed. The Play-only
layout was checked separately without test categories.

In the final port recording, frames 472–475 show the glass separating
and shrinking into the menu from its pressed size. After dismissal the
buttons separate again and Play joins Bookmark on press (frame 606).
The native probe and the port use different backdrops. These captures
check button behavior, not a full native app match.

All 1,516 UIButton cases passed with the optional PNG gallery exporter
omitted as above. Model tests and simulator and iPhoneOS builds passed.
The signed iPhoneOS build installed in place on iPhone Pro XITRIX
(iPhone 15 Pro Max). CoreDevice confirmed launch and the process was
running from the newly installed bundle three seconds later. The visual
and interaction checks above were performed in the simulator only.

## Downloads tab symbol · 25 December 2026

An iPhone 18 Pro Max simulator running iOS 27.3 (24C5049d) displayed the
same four Russian titles, normal and selected symbols in a native UIKit
tab controller and ReManga. Both captures used portrait, light appearance
and resting tabs with History or Downloads selected. The native image
views reported 18-point medium weight and large scale. Their Downloads
alignment insets were 6 points above and 3 below for the outline and
4 above and 3 below for the filled variant.

At 3×, pixels with red below 130 in the icon region of the
[captures](verification/updates/downloads-tab.png) spanned 55 × 66
and 59 × 71 pixels in the original port. The updated port and UIKit
both measured 61 × 72 in each state, with matching origins.

`UITabBarControllerTests`, `scripts/test.sh`, `scripts/build.sh simulator`
and `scripts/build.sh ios` passed. The signed build installed in place
on iPhone Pro XITRIX (iPhone 15 Pro Max). CoreDevice confirmed launch
and the process was running from the updated bundle after three seconds.
The visual comparison was simulator-only. Portable raster rendering was
not tested.

## Swipe dismissal highlight · 25 December 2026

XCTest revealed Удалить on the first isolated History row and pressed the
shifted content for 0.55 seconds on an iPhone 18 Pro Max simulator running
iOS 27.3 (24C5049d). The [recorded frames](verification/swipe/retap.png)
show the extra full-width tint on the original build only. Both releases
closed the actions. No real history entries were used.

The new touch-down assertions failed for both edges before the fix.
The updated list and core collection suites, model tests, simulator and
iPhoneOS builds passed. The signed update installed in place on iPhone
Pro XITRIX (iPhone 15 Pro Max). CoreDevice confirmed that the new bundle
launched and remained running three seconds later. Swipe interactions
were checked in the simulator only.

## History Play button · 25 December 2026

On an iPhone 18 Pro Max simulator with iOS 27.3 (24C5049d), a temporary
UIKit app loaded the original `ListViewMangaCell.xib` and assigned
`play.fill` for the normal state as in Swift. The first isolated History
row used the same title, subtitle, width, button position and light
appearance. The native image view measured 19⅓ × 22 points.

In the [3× captures](verification/updates/history-play.png), measuring
the white glyph inside the blue circle at a red channel threshold above
128 gave 24 × 27 pixels before, 47 × 53 after and 46 × 53 in UIKit.
All three port rows, including the multiline row, gave identical glyph
dimensions. The button diameter remained 150 pixels throughout.

The fixed-frame assertions failed on the original library. All 1,521
UIButton cases passed with the optional PNG gallery exporter omitted
from the simulator harness. The list suite, model tests, simulator and
iPhoneOS builds passed. No physical device test was run for this change.

## Reader toolbar · 25 December 2026

Model tests, simulator and iPhoneOS builds passed. The NXKit toolbar
overflow suite passed on the simulator, including the done to plain
transition and clearing the tint on a custom view.

XCTest tapped a separate simulator app on iPhone 18 Pro Max at 440 × 956
points, 3×. It used the production reader and services with an in-memory
test account, two chapters, delayed bookmark groups and local HTTP
responses. Screenshots showed a pink filled Like at 42, an outline at
41 after removal and pink at 42 after adding it back. Chapter 2 showed
an unliked 84 and returning to chapter 1 restored 42. The menu check
moved from Читаю to Буду читать, disappeared on reselection and appeared
on Прочитано. The bookmark switched between green filled and outline.
No live account writes or side-by-side Swift captures were performed.

The signed iPhoneOS build passed strict signature verification. CoreDevice
installed ru.xitrix.remanga.nxkit in place on iPhone Pro XITRIX (iPhone
15 Pro Max) and launched it. The running process matched the new install
path and launch PID 82449. Physical verification covered startup only.

## Reader bookmark menu transition · 25 December 2026

A UIKit harness loaded the Swift reader XIB with the plain toolbar button
configurations and a three-group checked menu. XCTest exercised the native
harness and the NXKit reader on the same iPhone 18 Pro Max simulator,
iOS 27.3, 440 × 956 points at 3×, light appearance and black background
behind the toolbar. The comparison uses the toolbar region only. The
native harness rendered the bookmark black and the NXKit fixture used a
green accent. The recordings were inspected frame by frame and sampled
by phase because the simulator emitted variable frame intervals.

The NXKit fixture used local account responses. Opening, outside dismissal,
removing the checked group and adding another group were verified. The
menu returned to the button and the filled icon changed to an outline
and back. No live library changes were made.

The model suite, simulator build and iPhoneOS build passed. Toolbar overflow
and all 1,522 UIButton cases passed on the simulator with the optional PNG
gallery exporter omitted. The new case checks a capsule-sized opening,
bottom alignment, automatic ordering and retinting during the return.

The signed build passed strict signature verification and installed in
place on iPhone Pro XITRIX (iPhone 15 Pro Max). CoreDevice launched
`ru.xitrix.remanga.nxkit` and the running process matched the new install
path and launch PID 82559. Physical verification covered startup only.

## Reader bookmark two-surface glass morph · 25 December 2026

The prior installation above used the single-surface version. For this
revision the same simulator and UIKit reader XIB recording were compared
with fresh XCTest recordings of the NXKit reader. The shared glass
container now shows a rounded source and a second expanding surface.
Inspection covered opening, tapping outside and selecting groups that
remove or restore the bookmark. No square flash appeared in the sampled
frames. Requests used local responses.

The [comparison](verification/updates/reader-bookmark-morph.png) pairs
opening and closing frames by phase. The [CSV](verification/updates/reader-bookmark-morph.csv)
uses recording timestamps rounded to milliseconds. NXKit's second opening
and first outside dismissal are shown separately. For the black toolbar
background, the visible extent above the toolbar was measured from pixels
brighter than 55/255 in a grayscale crop at one pixel per point, between
y = 686 and y = 870 points. Opening starts when the menu first enters
that region. It reached 245 of 250 points in 149 ms for UIKit and 135 ms
for NXKit. From the first visible contraction until the menu left that
region took 210 ms for UIKit and 198 ms for NXKit. These are thresholds
from individual variable-rate recordings, not full animation durations.

Simulator and iPhoneOS builds, model tests, toolbar overflow and all
1,522 UIButton cases passed. The simulator harness omits the optional
PNG gallery exporter. The toolbar regression checks two visible surfaces,
the moving capsule radius, ordering, retinting and restoration.

The two-surface build passed strict signature verification and installed
in place on iPhone Pro XITRIX (iPhone 15 Pro Max). CoreDevice launched
`ru.xitrix.remanga.nxkit` and the running process matched the new install
path and launch PID 82603. Physical verification covered startup only.

### UIColorPickerViewController · 25 December 2026

Built the standalone UIKit fixture under `ThirdParty/NXKit/Demo/ColorPickerComparison` and an isolated NXKit simulator host linked against the same UIKit library as ReManga. Both used iPhone 18 Pro Max, iOS 27.3 (24C5049d), 440 × 956 points at 3×, portrait, light appearance and sRGB 33CC66 with 65% opacity. The comparison images crop the same area around the picker and show UIKit on the left. The default saved swatches were present in both captures.

| Control | Observation | Mean absolute channel difference |
| --- | --- | --- |
| [Grid](verification/color-picker/grid.png) | All 120 swatch centers matched exactly. Touch at (135, 325) selected 7A219E. | 0.06 |
| [Spectrum](verification/color-picker/spectrum.png) | Touch at (275, 377) selected 0073D7 after correcting the brightness and hue curves. | 0.33 |
| [Sliders](verification/color-picker/sliders.png) | Both showed RGB 0, 115, 215 and 65% opacity. | 3.25 |

Differences are absolute RGB component deltas on a 0–255 scale, averaged over the 408 × 340 point mode area at (16, 183) in the original 3× screenshots. This measures three static states. It does not measure animation timing or establish full visual parity.

Simulator interactions covered spectrum drag through release, opacity drag, hex replacement with ABCDEF, switching to Display P3 and back, adding a swatch, reselecting it after a relaunch, long-press deletion, sampling the red tile and closing. The first automated keyboard attempt hit the simulator's introductory keyboard prompt. After dismissing it, direct key taps replaced the selected text and produced RGB 171, 205, 239. Dark appearance was also checked against UIKit. ReManga's isolated `--capture=color-picker` flow opened the Profile picker, showed Profile through the sampling overlay, cancelled sampling, changed tint and dismissed back to the updated Profile. The simulator was restored to light appearance.

`scripts/test.sh`, `scripts/build.sh simulator` and `scripts/build.sh ios` passed. ColorPickerTests, SegmentedControlTests and UIControlTests passed against the simulator libraries. Picker regression coverage includes default properties, exposure bounds, color conversion, spectrum round trips, terminal callbacks, the legacy delegate and compact layout. Full HDR presentation, wide-gamut rendering, tablet popovers and other platforms were not verified.

The signed RelWithDebInfo build passed strict signature verification. CoreDevice installed `ru.xitrix.remanga.nxkit` in place on iPhone Pro XITRIX (iPhone 15 Pro Max) and launched it. The running process matched the new installation path and launch PID 82651. Physical verification covered startup only.

#### Picker slider follow-up

Used REA Mach-O inspection and arm64 disassembly of the iOS 27.3 (24C5049d) simulator's ColorPickerUIService. The slider setup and a separate instrumented UIKit reproduction are documented in the [comparison fixture](../ThirdParty/NXKit/Demo/ColorPickerComparison/README.md#slider-assembly). The private hierarchy measurements come from that reproduction. The side-by-side screenshots use the public system picker.

XCTest drove the same iPhone 18 Pro Max simulator at 440 × 956 points, 3× portrait, from sRGB 33CC66 at 65% opacity. In Sliders, hold at (216, 583), pull through x 316 and 355 to 417 and release. Repeat in dark appearance, then drag red from (89, 225) along the same path. Compare [light opacity](verification/color-picker/slider-lens.png), [dark opacity](verification/color-picker/slider-lens-dark.png) and [dark red](verification/color-picker/slider-red-dark.png). Both pickers reached 100% and red 255. Distant track taps left the values unchanged. These are selected interaction states. The final spring adjustment was checked numerically against the native presentation samples at 200 and 400 ms.

The model tests and simulator and device builds passed via `scripts/test.sh`, `scripts/build.sh simulator` and `scripts/build.sh ios`. ColorPickerTests, UISliderTests and UIControlTests passed against the simulator libraries. The test runner omitted the optional UISliderTests PNG export entry point because the simulator Skia library lacks that encoder. All normal assertions ran, including 608 endpoint samples and six native touch traces.

On 2026-12-25 the slider build passed strict signature verification and installed in place on iPhone Pro XITRIX (iPhone 15 Pro Max). Four seconds after launch, the running process matched both the new installation path and the CoreDevice launch receipt. This device check covered startup only. The slider comparisons above used the simulator.

#### Picker release, tint and header glass

On the same iOS 27.3 iPhone 18 Pro Max simulator in dark mode, recorded the public picker and isolated NXKit hosts with the same initial color and a stationary 0.8 s press at (216, 583). [Release frames](verification/color-picker/release-comparison.png) are aligned by the reappearing white ring, resampled at 60 Hz and shown at approximately −100, 0, 50, 100, 150, 200, 300, 400 and 550 ms. Top to bottom are UIKit, previous NXKit and corrected NXKit. These are screen recordings, not display timing benchmarks. The [UIKit trace](../ThirdParty/NXKit/Demo/ColorPickerComparison/README.md#release) measured the separate blur, displacement and border inputs.

The NXKit fixture used Profile's window tint update without persistence. [Hex label captures](verification/color-picker/hex-tint.png) show green 33CC66 followed by yellow FFCC66. For the [eyedropper test](verification/color-picker/stretched-eyedropper.png), begin at (398, 101), move horizontally to (375, 101) to avoid the sheet pan, then pull to (52, 884). The stretched glass now filters the part of Sliders beneath it. This check covers the color picker header.

The model suite, simulator and device builds, ColorPickerTests, UISliderTests, LensViewTests and UIButtonTests passed. The simulator tests omit the optional slider and button PNG export commands. Strict signature verification passed. CoreDevice updated the existing installation on iPhone Pro XITRIX and the launch receipt matched the running executable and process five seconds later. Physical verification covers startup only.

#### Adaptive layout and software keyboard · 25 December 2026

Compared the standalone UIKit fixture and an isolated NXKit host on iOS 27.3 (24C5049d), light appearance, sRGB 33CC66 with 65% alpha. XCTest rotated the presented picker, selected all three modes, scrolled the Sliders page to its limit and returned to portrait. The iPhone 17e simulator (844 × 390) showed [two 346-point columns](verification/color-picker/landscape-sliders.png) and a [reachable hex row](verification/color-picker/landscape-end.png). The iPhone 18 Pro Max simulator (956 × 440) had two 387-point columns. The larger UIKit simulator retained one extra swatch. On both devices the spectrum marker now appears at the projected location without changing the displayed color.

The larger simulator also covered [hex editing](verification/color-picker/landscape-keyboard.png), Done, refocusing hex, [rotation into portrait while editing](verification/color-picker/portrait-editing.png), rotating back and [dismissing again](verification/color-picker/landscape-dismiss.png). The first landscape reveal aligned the bottom of the field with the 180-point keyboard at y 260. Editing survived both rotations and dismissal returned to the prior bottom scroll position. [Portrait opacity](verification/color-picker/portrait-number-pad.png) remains visible. UIKit reserves space for a number-pad checkmark that NXKit lacks. Landscape pairs show UIKit above NXKit. Portrait pairs show UIKit on the left. Header blur and text selection differ.

Before the rotation fix a diagnostic run recorded one rotation draw and 5,170 late callbacks with an intermediate window size stuck at 477.182 × 918.818. After the fix the fixture reached 956 × 440 and returned to 440 × 956. This verifies final geometry, not intermediate frame pacing.

`scripts/test.sh`, `scripts/build.sh simulator` and the unsigned `scripts/build.sh ios` build passed. Simulator runs passed LayoutPassTests, ColorPickerTests, SheetPresentationTests and UISliderTests. The isolated slider runner omits its optional PNG export entry point due to the linked Skia configuration. The smaller simulator checks preceded the final keyboard rotation adjustment, which was exercised on the larger simulator. No physical device installation or testing was performed for this change.

#### Adaptive picker device installation · 25 December 2026

Signed the RelWithDebInfo arm64 build (UUID `19672A7A-3A2B-3728-BC6A-0FF637C67842`) with the existing development profile and app entitlements. Strict signature verification passed. Installed `ru.xitrix.remanga.nxkit` in place on iPhone Pro XITRIX (iPhone 15 Pro Max) and launched it. Four seconds later PID 82783 matched the new installation path. This confirms deployment and launch. The layout and keyboard comparisons above were performed on simulators.

#### Picker axis animation and installation · 25 December 2026

On the iOS 27.3 iPhone 18 Pro Max simulator the isolated picker recorded [layout samples in points](verification/color-picker/axis-layout.csv) after each layout. The four rotations recorded 14, 7, 6 and 15 distinct intermediate widths respectively. Rotations two and three kept the hex keyboard open. In every recorded Sliders pose the palette began below or to the right of the editor controls. Screenshots confirmed the active hex selection in both orientations and the restored portrait layout after dismissal. These counts describe layout samples, not GPU presentation or a physical frame rate.

The model suite, LayoutPassTests and ColorPickerTests passed, including crossover, reversal and keyboard relayout. Both simulator and RelWithDebInfo iOS builds succeeded. Signed and strictly verified the arm64 build with UUID `3C4F0148-8E5E-3AB0-83C4-AFDF0988B9A2`. Installed in place on iPhone Pro XITRIX and launched it. PID 82841 matched the new installation four seconds later. Physical verification covered installation and launch only.

#### Picker navigation · 25 December 2026

Compared the standalone UIKit reference and isolated NXKit host on an iOS 27.3 iPhone 18 Pro Max simulator (956 × 440 landscape, sRGB 33CC66, 65% opacity). The dark-mode [resting](verification/color-picker/navigation-dark.png), [scrolled](verification/color-picker/navigation-dark-scroll.png) and [keyboard](verification/color-picker/navigation-dark-hex.png) captures show the soft pocket and the intentional field contrast. The first navigation build measured #2C2C2E on #000000 for the red and hex fields. XCTest also opened the eyedropper, canceled sampling and closed the picker. Light mode was checked before the dark canvas adjustment.

ReManga model, navigation, sheet presentation, picker and 223 scroll edge checks passed. The simulator edge runner excluded the optional PNG encoder calls. Simulator and iPhoneOS builds passed. The signed arm64 build `80F0DED5-EBE8-3B66-86B4-DC7716292BB5` installed in place on iPhone Pro XITRIX and PID 82858 matched the new installation path four seconds after launch. Device checks covered deployment and launch.

#### Compact-height sheet colors · 25 December 2026

[Public trait traces](verification/color-picker/presentation-levels.txt) on the same dark-mode simulator captured portrait, landscape and portrait again. The picker kept form-sheet style and the plain controller kept page-sheet style. Both the controller and its view changed from elevated to base and back. The edge-attached page sheet stayed elevated at 832 × 420 in landscape. All three reported a full-screen presentation context throughout.

The linked navigation captures above now show the shared sheet fix. At rest the NXKit red and hex fields measured #1C1C1E against #000000. UIKit measured #000000 at both field sample points. XCTest repeated scrolling, hex editing, portrait return, sampling cancellation and close. Model, picker, sheet, navigation and 223 scroll edge checks passed again, with the same encoder exclusions. Both simulator and iPhoneOS builds passed.

The signed arm64 build `8D9638BA-5C0C-33F4-9BE2-A6F0F5B20AEB` installed in place on iPhone Pro XITRIX. A separate device query confirmed the bundle and installation path. The first launch request was blocked by the lock screen. On retry, PID 82968 was still running from the updated installation path four seconds after launch. Device checks covered deployment and launch. Visual checks used the simulator.

#### Back-button history · 26 December 2026

Compared an isolated UIKit navigation stack with NXKit on iPhone 18 Pro Max, iOS 27.3 (24C5049d), light appearance, 440 × 956 points at 3×. Both fixtures used Library → Series → Chapters → Reader, a plain system background and inline titles. The [paired capture](verification/navigation/back-history.png) crops the top of each screen during the hold. A second native fixture confirmed a single prior destination, custom back button titles, explicit navigation titles and empty labels for untitled destinations, including a custom title view.

XCTest exercised the automatic Back control. A short tap returned to Chapters. A hold and drag to the second row in both apps returned to Series. In NXKit releasing and tapping Library returned to the root. Repeated the latter after fixing restoration of the retired glass surface and checked the result at the first and subsequent capture. This compares settled states and selection, without establishing exact motion timing.

Both simulator and iPhoneOS builds and ReManga model tests passed. Simulator runners passed UIKit navigation, interactive navigation and 1,522 button checks. The runners omit optional image export paths. The visual comparison used isolated fixtures. Authenticated ReManga routes were not exercised.

The signed arm64 build `913E3157-6447-3B15-BE98-8D5DF4B225BC` installed in place on iPhone Pro XITRIX. PID 83015 was still running from the new installation path four seconds after launch. Hardware checks covered installation and launch.
