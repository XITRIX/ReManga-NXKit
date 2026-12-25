# Source-port parity ledger

Reference: native ReManga working tree based on `720f8e9`; SDK base `1e613eb3`. Audit: 17 November 2026. Pixel parity is not achieved. This ledger supersedes the earlier app-local prototype description.

| Area | Current source translation | Remaining differences |
| --- | --- | --- |
| Structure/dependency | Original screen/view-model/cell basenames under ReManga; original XIBs retained; MvvmFoundation binding and collection helpers translated. Independent UIKit-only app with a pinned NXKit submodule. | Social auth and alternate provider files remain. NXKit uses programmatic translations of the XIB constraints. |
| Root/catalog | Original four tabs, flow grid, MangaCell cover/title/badge dimensions, actual collection/diffable/search APIs, source sort/filter bar items only; tag navigation retains the source title/configuration. | UIKit chrome/material/text shaping and activation transitions need further matched capture checks. |
| Bookmark badge blur | Catalog and Bookmarks sample the live scene behind the badges. Small groups with a proven uniform prefix and CPU-readable inputs filter their current reduced backdrop on the CPU. Badge geometry and labels render at full density. | The native vibrancy effect and exact blur kernel remain unmatched. |
| Simulator frame pacing | Simulator Metal loads precompiled libraries as screens use them. Reader Comments fits incoming page rows in small batches, and Details keeps full-description measurement separate from visible layout. | The tested Simulator runtime advertises 60 Hz. CPU and GPU timings measure work against the 8.33 ms budget. |
| Scroll-view edges | ReManga scroll views and long menus inherit UIKit's bounce default on overflowing axes. History, Downloads, and Profile get short-content vertical bounce from their compositional list layouts. Catalog Filters explicitly disables bounce, matching its native XIB. | Physical-device checks of short-list gestures remain pending. |
| Navigation on short lists | Fitting title and search rows reserve space above the content at rest and collapse temporarily with an upward rubber-band pull. The top scroll pocket follows the visible bar. When only the title fits, search can settle fully collapsed. | The requested title-only rule differs from the native borderline fixture, which settled with both rows collapsed. |
| Short-list presentation cadence | Physical Profile pulls reached 114.6 fps on average and the first 300 ms of return reached 116.5 fps in the installed build. | The tail of spring return produces fewer distinct presentations. Native cadence has not been measured in this device comparison. |
| Filters | Original hierarchical section snapshots, source cells, expansion, multiselect and clear/close controls. | Detent animation remains a fade prototype; scroll handoff, keyboard/tablet adaptation and exact material/corner optics remain incomplete. |
| Details | Thin source controller, full-width cover, overlaid title/aliases, palette/FluidGradient port, header cap, stats/selector/description/tags/translators/similars/chapter/comment cells. Tag pills use the source's tertiary system fill and the expand pill uses the inherited tint. No invented download navigation item. | Initial header positioning, exact gradient animation/color-space behavior, native text shaping and full HTML/CSS fidelity remain unmatched. |
| Reader | Original standalone controller owns UINavigationBar/UIToolbar; source page cells, chapter title menu, previous/next, pull-to-next, tap/velocity chrome hiding, pinch, comments sheet and paid-chapter overlay. Signed-in chapter lists and page requests use server purchase entitlements. | Header intrinsic height, exact glass/symbol metrics, gesture thresholds, status-bar hiding, keyboard avoidance and remaining account activity writes need further work. Live billing remains unverified. |
| History/downloads | Source list cells, continue spinner, resume directly from History, DownloadDetails chapter list, offline reader and trailing swipe deletion. | Reactive download rows and queue management, exact swipe timing, accessibility and automatic RTL. |
| Profile and bookmarks | The Re:Manga account row opens the source email chooser and credential alert. A signed-in row opens Profile Details, which links to the server-backed bookmark grid and sign-out. The grid filters by categories present in the list. Manga Details uses the source checked category menu to set, change or remove a bookmark. | Credential alert styling and Password AutoFill differ from UIKit. Social login and alternate backends remain. See the separate color picker comparison below. |
| Backend selection | Persisted source popup values. Selecting an unported backend now visibly reports the missing adapter and clears ReManga content. | NewManga/MangaDex adapters are not implemented; the app never silently relabels ReManga data. |
| Cross-platform | Shared C++ UIKit screens, Apple HTTP transport, libcurl on Switch, portable symbol provider. | Switch hardware/focus/network verification; fallback icons differ from Apple's system catalog. |
| Gamepad navigation | The Switch uses NXKit’s existing bottom glass bar. Entry lands on the selected tab, Up or Confirm enters its content, and L/R focus the destination content. Moving Up enters the navigation item group on the source side when available. Focused cells lift above sibling views and directional reveal animates the actual scroll offset. Controller-focused buttons, tabs, and menu rows use a bright face with contrasting content. Details uses natural controller scrolling across passive sections, then focuses the next visible chapter or embedded control. | The original Switch recording showed clipped rows and abrupt scroll. Regression tests cover the corrected focus route, stable collection geometry, and interruption of scroll animation. Console interaction with the replacement build remains to be verified. |
| Switch 2 (kaiHEN) | Shared C++ UIKit screens with libounce, OunceVK, Inter and the authored portable symbols. | Console launch, live HTTPS, input and visual parity remain unverified. Inter and the icons differ from the native iOS assets. |

Switch 2 shader baking uses NXKit's offscreen rendering cases. An optional
coverage run replays Catalog, Search, Filters, Details, Reader, and the
library tabs with offline data and reports pipelines the shared seed missed.
The packaged cache is specific to the renderer and compatible driver.

Switch 2 requests the native handheld drawable with the existing logical UI
geometry. Shared label fitting preserves line coverage at the fitted width,
and the app reads its bundled Inter fonts from mounted RomFS before drawing.
The console confirmed the 1920×1080 drawable. The baseline and font-loading
follow-up still needs a matched console capture.

Switch covers can decode WebP through the shared image path. The current
Catalog serves a mix of WebP and JPEG, and the updated build still needs a
physical Catalog check.

Screenshots in `reference/` are from the unchanged Swift app. `verification/source-port-*.png` are from the source port. Older prototype captures, if retained, are not evidence for this implementation. Use the same device, theme, content, scroll position and navigation lifecycle before drawing visual conclusions.

Native comparison found and fixed shared defects in zero-viewport large-title initialization, offscreen Retina self-sizing, grouped section margins, header separators, initial explicit-inset anchoring, default tab symbol sizing, elevated traits and controller-root override preservation during attachment. Profile starts with the native 106-point bar, content offset -168 and 16-point group insets. The settled native Profile hierarchy measures 492.6667 points of content and 48-point unauthenticated rows; the port's rounded 493-point content measurement does not establish a remaining 3-point source-layout gap. The earlier 496-point/49.6667-row native capture was a transient initial state. No compensating app row height was added. Accessory, separator and material appearance still require matched visual review.

The current source audit restored Profile currency/subtitle visibility, currency color, avatar loading and selection predicates; source list-cell margins, accessory-aware sizing, centered artwork/badge and backend-logo tint; and DownloadDetails deletion eligibility and natural chapter sorting. These changes build in the current Simulator, signed iPhone and Switch products. Matching unauthenticated captures were reviewed; authenticated account/avatar behavior remains unverified.

The offline [side-by-side report](verification/parity/index.html) uses the editable [manifest](verification/parity/manifest.json) to keep capture availability separate from explicit visual review. A pair of screenshots alone does not verify interaction behavior or pixel parity.

The 17 November comparison report contains 13 reviewed native/port pairs out of 15 scenarios, each tied to capture hashes. That pass lacked valid native counterparts for ReaderComments and ColorPicker. The Search pair predates the 29 November activation update.

This pass restored native collapsed Filters geometry (404-point custom detent plus live safe area), maximum-detent full-width opaque presentation, sidebar text/accessory spacing and separator alignment. Reader toolbar capsules/overflow and paid-button corners follow native evidence. Remaining measured gaps include Reader header height (44 versus 49.333 points), Details header fitting (about 6.083 points), chapter-row fitting and subpixel grid origins. Exact symbol metrics and materials still differ. App-specific compensating heights were not introduced.

The Catalog idle rendering fix is in the NXKit submodule. Drawing an unchanged button no longer queues a configuration update. Measuring the idle refresh rate on a physical iPhone remains open for this checkout.

Catalog search collapses before the large navigation title. The search text and icons stay full size and centered as the shrinking bounds clip them from the top and bottom. A matched native-device capture of the intermediate scroll positions remains open.

The search capsule starts shrinking with the first scroll movement. Its text and icons fade from full opacity to zero over the first half of the collapse.

Search follows the large title and its screen during animated pushes, pops and edge swipes. A cancelled swipe restores the source screen's search.

Catalog search activation moves the field to the 54-point inline navigation row, fades the ordinary chrome, and brings in the trailing 44-point glass close button. For an empty query, `UITextField` blinks the caret before the placeholder. The matched Simulator recordings confirm the resting geometry and show differences in early activation frame pacing and the timing of the title's return.

The active search field and X render through one glass container, with separate touch feedback and hit targets. The text, caret, magnifier and inline Clear move with the field's glass when pressed.

During the 220 ms focus transition, the shrinking field keeps the placeholder at
its original glyph size. The transition requests up to 120 FPS and follows the
iOS display link.

The shared glass renderer starts preparing its two-member SkSL program in the background across platforms. Startup cost and first-draw timing on Android and Switch remain unmeasured.

Vertical soft scroll-edge effects extend 12 points past the live chrome boundary to improve readability.

During active search, the top soft pocket ends above the search row so its glass renders over direct content.

Closing search at the top restores the expanded title and search field. Closing after scrolling keeps the current content position and returns to the inline title.

Compact landscape navigation on rounded displays uses a separate bar region
computed by NXKit from the window geometry. Details keeps its cover and list
backgrounds edge to edge. Cell content follows the live side safe areas and
list margins. Exact native bar placement across devices remains unverified.

Navigation bars in windows without a system top inset reserve the standard
16-point edge margin for glass button expansion. The console uses the shared
navigation layout, and physical-device verification of the press is pending.

The Details “Похожее” carousel spans the full row, scrolls within the live
side margins, and carries its horizontal indicator under the floating tab bar.
A vertical indicator can sit at an unobstructed trailing window edge even
when the content has a trailing safe-area inset. Native rounded-screen
bounding path placement remains a separate parity gap.

Scroll indicators stay visible when a smoothed touch drag on Switch hands off
to inertia. The fade starts after deceleration, edge bounce, or slow-release
settling finishes. The touch-release sequence still needs a matched console
and iOS check.

Details displays the cover as soon as its raster is ready and installs the
fluid gradient when the palette returns from the asset worker. The gradient
uses the source palette and motion, with a smaller intermediate for its
broad blur. Raster comparisons of the two paths differ by at most two
8-bit channel values in the tested cases.

## iOS rotation and layout freshness

Catalog search now lays out from the iOS window geometry while the system keyboard is visible. Details cells resolve content margins in the same pass when bounds and safe areas change, including the first frame after a rotation in the background. The native Metal view animates the rotation while NXKit relayouts and redraws intermediate sizes on the display clock. Matched native/device verification of these three paths remains open.

Physical iPhone traces confirm that Details presents more distinct intermediate layouts from a stable Metal backing. The temporary raster density is capped during rotation and returns to native density afterward. The Catalog Search replay covers the system keyboard in portrait and landscape, plus a landscape-to-portrait resume in the same process. Matched Swift-reference footage remains open.

The post-rotation Metal handoff improves the first scroll on Details and
Catalog. In the first 300 ms of each device replay, the median interval between
presented frames was 8.34 ms. Landscape Details still missed some refreshes.
The measurements and replay conditions are in [Verification](VERIFICATION.md#iphone-post-rotation-collection-scrolling--2-december-2026).

## iOS cover and resource decoding

The iPhone development build now decodes JPEG and PNG when the linked Skia archive supplies only WebP. The fallback runs in the existing image-loading path.


## Shared search, segmented, and activity controls

Catalog search uses NXKit's updated 17-point medium typography, magnifier and
clear button. Segmented selection uses the shared LiquidLens, and loading
indicators use NXKit's radial spoke animation. The component geometry and state
checks used native UIKit fixtures on iOS 27.3. See the [NXKit controls
comparison](../ThirdParty/NXKit/docs/controls/components.md) for the API
coverage and visual treatment.

Catalog's Cancel X stays centered in the moving button material. On Details,
the selection lens tracks horizontal motion within and across segments. It
settles on the new selection after release and has no resting rim. The
component comparison tracks the remaining differences from UIKit.

Catalog Search uses the larger system close symbol and adapts its row inset
to wider navigation viewports. On 402- and 440-point Simulator viewports,
the button inset and visible X dimensions agreed with the native fixture.
The visible X center remained one pixel farther right in both captures.

The Details selection lens grows around its center during contact. A drag
that begins on the control continues above, below, and beyond the ends of
the row without prematurely switching the Details content.
The resting lens uses the measured UIKit control foreground color. Dark
appearance composites the translucent tint over the track and page.

The Details lens also refracts the selected title and image layers. The
moving aperture determines which parts of each label use the regular and
selected appearance.

The Details lens stays flat during a quick vertical swipe. Horizontal
recognition or a stationary hold starts the lift and captures the contact
through movement outside the row. The lens starts from its visible position
and lifts as it moves toward the captured touch. A confirmed tap on a
different segment raises the lens, moves it to the new segment, and lowers
it there.

### Glass menu self-reflection

The iOS 27.0 UIKit menu uses a separate foreground displacement pass during
its Glass morph. The NXKit submodule now bends and reflects live text and
symbols near the animated shoulder. The reflection falls away when the menu
settles. The navigation symbols draw after the paired glass samples its
backdrop and retain their fade and blur. Exact native displacement remains
approximate. The reproduction notes are in
`ThirdParty/NXKit/docs/menu/README.md`.

The menu opening now accelerates from rest and retains foreground diffusion
as rows become readable. The wider blend smooths the join to the shared
platter. The matched iOS 27 Simulator comparison is documented in
`ThirdParty/NXKit/docs/menu/README.md`.

### Glass menu foreground lensing · 3 December 2026

The NXKit submodule uses the size scaling recovered from iOS 27 AnimationKit
and the native four-row menu's measured displacement, blur, and lens-height
curves. A single foreground warp bends glyphs near the rim. The opening
descent and transient shoulder rounding follow the measured contour. Private portal alignment,
navigation-source foreground optics, and exact spring parameters remain
open. See `ThirdParty/NXKit/docs/menu/rea-optics.md`.

### Shared-platter menu collapse

NXKit widens and shortens the returning bulb as it meets the navigation
platter. A fading menu bubble leaves the visible platter material intact
during the overlap.

### Menu closing pace and navigation symbols

The shared navigation menu retains its size longer on the way back to
the platter. The carrier crops and softens its bar symbols at their
resting size during the morph.

### Navigation glass rim during menu reconnection

The shared carrier now shows its glass rim as the menu returns to the
navigation platter. The bar symbols continue to reveal separately through
their crop and blur.

### Navigation glass cap during menu reconnection

The returning navigation glass uses a rounded outline at its current width.
Its foreground crop and the shared glass union follow that outline.

### Menu content and touch

The shared UIKit module lays out the state mark, action symbol, title,
subtitle, and submenu chevron independently. Menu presets exercise text,
symbols, selected and mixed states, disabled and destructive actions, inline
sections, compact rows, scrolling, and deferred loading. Submenus open beside
the selected row on top of the dimmed parent menu.

A contact can move between enabled rows and activate the row at release.
The presented menu takes over a contact that starts on its source. Disabled
rows ignore taps, ending a row drag outside preserves the menu, and a
scrolling list cancels the tentative row selection when the pan takes over.
The glass follows the scrolling contact until the finger lifts.
A tap that starts outside dismisses the menu and is consumed. A pan that
starts outside can start scrolling the underlying view while the menu
closes.

The menu grows from the source's center while the presenting glass contracts
and moves toward the resting panel. Opening settles with a damped spring.
Dismissal drops the pane briefly before the elongated return. It follows
its source if the underlying view scrolls. A glass-backed controller or
compact panel uses the same paired animation.
Standalone glass button artwork composites above the transitioning glass and
the menu rows keep their own refraction.

Menu glass concentrates light at touch-down, then spreads it as the finger
drags. The pane stays at its resting size during a stationary press and
stretches more strongly when the finger pulls beyond its edge. The pane
and foreground deform together and the selection capsule uses ease-out
for each row change. The opening refraction pass resolves foreground
details at display density. In Catalog, the sort menu composites above the
search field, so the search capsule appears through the glass as part of
the backdrop.

The NXKit Demo exposes these behaviors under **System UI elements → Menu**.
The [UIKit reference procedure](../ThirdParty/NXKit/Demo/MenuComparison/README.md)
covers matching light and dark screenshots and touch recordings.

## UIViewController presentation

NXKit now owns the modal presentation paths shared by ReManga and the Demo.
The presentation Demo includes compact sheets with medium, large and
content-sized detents, contextual overlays, popovers, custom cards, and zoom
from content buttons and navigation-bar items. The UIKit reference runs the
same cases, including release and cancellation of interactive dismissal.
[Presentation comparison](../ThirdParty/NXKit/Demo/PresentationComparison/README.md)

Compact medium and custom detent content markers matched on the iPhone 18 Pro
simulator. The measured marker does not establish parity for the chrome or
every animation frame. Tablet placement, keyboard adjustment and the complete
UIKit transition and adaptive delegate contracts remain gaps.

### Card elevation and interactive presentation

Presented cards inherit the elevated interface level. All six standard and
grouped background colors use the UIKit palette for the active appearance and
accessibility contrast. Full-screen and over-full-screen presentations use the
base level. Explicit presentation trait overrides still apply.

Sheet pans can begin in the body and can transfer from embedded scrolling
when content reaches its adjusted top. The sheet resizes between active
detents and translates below its smallest detent without shrinking its
content. Floating sheets use concentric bottom corners based on the visible
window geometry, including the medium detent.

View-based zoom renders frozen source and destination images at display
scale. The live origin remains hidden until dismissal. Navigation-item zoom
and anchored popovers animate the whole shared navigation glass platter with
the same shape and material handoff as menus. View-anchored popovers move
from the source rectangle with the arrow attached throughout the transition.

Growing to full height blends into a solid background while the viewport
and floating inset change. Navigation popover zoom uses a stable layout anchor and aligns
the glass with the content even when the presenting sheet is scaled.

A medium-to-large or large-to-medium swipe settles from the current card
position on a shorter, distance- and velocity-dependent curve. A subsequent
pan can reverse the moving card through either its body or embedded scroll.
The glass and controller content now deform as one rounded surface. The
same host stays mounted at full height with a solid fill. Glass follows
the scroll touch while the floating sheet expands. Reversing the same
scroll pan from below medium brings the card onscreen and expands it before
scrolling its content. Navigation zoom
preserves the position of the popover and source at the ends of the morph,
where only one material is visible. The navigation popover keeps its
translucent material as the animation hands off to the live controller.

### Floating sheet glass flex

UIKit's medium sheet uses automatic flex. NXKit applies the measured
four-point lift, 0.36-second spring response and 0.60 damping ratio at
full-width sheet sizes. The glass stretches around its live contact while
a body drag or embedded scroll moves the card, with stronger deformation
after the finger passes the resting outline. Native and portable motion
were compared on the iPhone 18 Pro simulator. Physical iPhone feel and
the exact native acceleration filter remain open.

Reader Comments retains its row geometry as a sheet changes height without
changing width. New comment pages and expanded replies measure the new rows
while existing ones preserve their frames. Gesture ownership and the live
glass transition use the same presentation path.

Floating sheets share the blur reductions within each frame and draw the
material from the current backdrop. The full-density outline, optical
profile, and contact motion remain in use. On-device pacing and raster
comparisons are recorded in [Verification](VERIFICATION.md).

Touch frames reuse the floating sheet's blur filter graph while sampling
the current scene. The blur passes skip the transparent area beyond the
stencil. A window with a forced appearance no longer redraws sheet text
when the system appearance differs.

Chapter Comments keeps loading pages for the reader's comment count.
Visible comment cells still load avatars and show the existing indicator.
Detached fitting cells measure text and actions without requesting avatars.

Image cache eviction no longer blocks the first frame. The 256 MiB budget,
oldest-first eviction and protection for downloaded chapters are unchanged.
The first image request can still wait for maintenance on a worker.

Catalog keeps its rows and scroll position when the saved session's profile
arrives. Bookmark labels may appear after the content because their lookup
requires the profile ID. Explicit sign-in and sign-out still refresh content.

Catalog pagination now preserves the existing cells for a pure append.
Bookmark badges retain live blur and full-resolution foreground labels.
The iPhone test used a scripted offset replay. Touch tracking and focus
animations on console have not been compared in this pass.

## 2026-12-25 Catalog and details navigation

Both pages draw at 3× throughout the tested push, pop and interactive
back gesture on a 3× canvas. The raster test updates both collections at
half progress and verifies cancellation. The [iPhone replay](VERIFICATION.md#native-resolution-navigation)
uses fixed Catalog and Details content. A matched comparison with native
ReManga and performance with live network updates remain open.

## 2026-12-23 Glass menu tint

A menu inherits the presenting glass tint as it appears. Both surfaces
transition to the menu tint and reverse together on dismissal, including
an interrupted opening. Exact native timing and visual parity on a device
still need comparison.

## 2026-12-23 Navigation glass and scroll pockets

Navigation glass now samples content before the top pocket blur. The pocket
still blurs around rounded corners and beneath the title. Native visual
parity and perspective transforms remain unverified.

## 2026-12-23 Status bar tap

The primary top-edge list accepts a status bar tap by default. Applications
can disable it using setScrollsToTop(false) or veto it in the delegate.
NXKit prioritizes the selected top-edge list even if another scroll view
is present. Native iPhone arbitration can reject multiple eligible views.
The physical gesture and exact animation timing still need device comparison.

## 2026-12-23 Repeated tab taps

Reselecting a tab returns to root while preserving the previous list
position. A subsequent tap reveals the large title and search field.
The root scroll respects scrollsToTop and delegate veto.

## 2026-12-23 Status bar touch filtering

The app rejects a system scroll request overlapping a navigation button
touch. The 80 ms release interval is an implementation choice. A system-only
tap within that interval may be ignored if the app receives no new contact.

## 2026-12-23 Manga details row interaction

Headers, translators and other informational rows no longer highlight or
select on tap. This deliberately narrows the Swift reference's permissive
default. Descriptions, tags, comments and similar titles keep their
existing child interactions.

## Comments and authenticated API requests, 2026-12-23

Title comments, chapter comments and replies use the current threaded API.
An empty title thread and a failed initial request now have distinct messages.
The existing vote buttons use authenticated writes. Comment composition remains
unfinished. The chapter confirmation uses the account balance when available.
Live voting, billing and signed-in UI parity have not been verified.

## Alert controller, 2026-12-23

The app uses the shared iOS 27-style alert presentation for sign-in, errors and payment confirmation. Anchored popovers and exact material rendering remain incomplete.

## Alert transition, 2026-12-23

The alert now animates interactive glass and foreground content separately.
The iOS 27 simulator comparison still shows small tint and font differences.

## Sliding alert actions, 2026-12-24

Horizontal and stacked alert buttons support drag selection. The action
under the finger at release wins. Disabled actions and cancelled touches
do not dispatch. Overflow lists retain scroll gesture cancellation.

## Menu and alert haptics, 2026-12-24

Alerts and menus tick again when a drag leaves an enabled action and
returns. Opening a menu does not produce a haptic.

### 2026-12-24 — Alert highlight blending

Destructive titles retain system red through press, slide, re-entry and cancellation. Disabled actions retain secondary label styling.

### 2026-12-24 — Alert panel tracking and silent menus

A drag from the header or a gap can select an enabled action. Starting on the dimmer cannot initiate an action drag.

### Navigation rubber-banding — 2026-12-24

Pulling down at the top moves the large title and inactive search bar together with Catalog content. The inline controls and active search stay anchored.

### Scroll position during resize — 2026-12-24

A portrait grid with three columns can rotate to five columns without losing the leading manga. Positions at the top and bottom stay pinned. Pagination alone preserves the offset. The SDK assumes stable index paths during rotation. A simultaneous reorder can change which item occupies that path.

## Text editing · 24 December 2026

**Partial.** Selection and replacement use UTF-16 offsets with grapheme-safe
editing. Both controls support caret dragging, range handles, word selection,
clipboard actions, hardware arrows and the iOS keyboard trackpad. Secure fields
mask text and disable copying and cutting. Word snapping and drag thresholds
can differ from UIKit. Full text services, bidirectional selection, marked-text
semantics and arbitrary keyboard avoidance remain incomplete.

### 2026-12-24 · Selection controls

The arrow in the compact menu expands on tap or a leading swipe and release.
The iOS comparison showed Look Up, Translate and Share in both menus. The
reference field also offered AutoFill and Search Web, while the NXKit client
offered Replace. Triple tap selects the entire document across paragraphs.

### 2026-12-24 · Writing Tools selection

Both editors follow the moving selection edge and ignore stale native range
callbacks during touch tracking. The standard edit menu stays out of the
way while Writing Tools is active. The live panel needs device verification.

### 2026-12-24 · Keyboard tracking and return

The keyboard stays still until the downward contact reaches its top edge,
tracks the finger and reopens on reversal. The pinned SDK handles trailing
newlines and scrolls the active editor through nested viewports. Interactive
tracking is iOS-specific. Floating keyboards remain unverified.

### 2026-12-24 · Manga details comment entry

The placeholder passes touches through as in the Swift reference XIB.
The larger editor frame intentionally extends into the surrounding padding
to make the entire writing area tappable. Send owns its original button frame.

## 2026-12-24 — Navigation input during slides

Catalog can receive a new drag while Manga Details is still sliding away.
A native UIKit window probe on iPhone 17 Pro, iOS 27.0 (24A434), hit the
destination at its final coordinates during both push and pop. The same
routing applies after swipe-back release, with cancellation returning
interaction to the original page. Swipe-back release was tested in NXKit only.

## 2026-12-24 — Fluid gradient cadence

Manga Details uses the normal NXKit cadence again, typically 30 Hz at
rest. The 10 Hz experiment caused visible jitter on the device. Scrolling
and navigation can still request higher rates. The random animation has
not been pixel-compared to the Swift app.

## 2026-12-24 — Catalog search focus

Catalog search keeps the original 220 ms ease-out and 120 Hz request.
The initial presentation compensates for two main-thread stalls. The
keyboard still uses the native responder and startup time varies. The
placeholder remains at its intrinsic width when space permits. A tap can
now complete the field's primary action as well as position the caret.
Automated replay measures visible frame delivery, not native visual parity.

## Reader chapter controls · 24 December 2026

The reader’s arrows advance and rewind chapters. The center title opens the single-selection chapter menu at the active chapter. The row stays centered where the available scroll range allows.

## Reader comments sheet · 24 December 2026

Compared the reader comments XIB and Swift KeyboardHandler. The composer tracks the docked keyboard through the floating sheet transform. Both bottom corners use the live display radius and gap through expansion. Side-by-side native visual parity remains unverified.

## Interactive keyboard dismissal · 24 December 2026

The comments sheet and composer now share the same live keyboard position during a drag. The comments list remains scrollable before the finger meets the keyboard. The existing composer constraint and scroll insets use the updated guide.

## Reader comments performance · 24 December 2026

The comments list progressively exposes measured rows. Scroll indicator length can change as new rows are added. Opening a thread inside the prepared range keeps its offscreen tail deferred. Native frame-rate parity has not been reached.

## Reader comments live glass · 24 December 2026

Reader comments retain live glass while presenting and dragging between detents. The device replay improved in all three phases but remains below 120 FPS. Light and dark 3× raster comparisons each showed 33 one-level channel differences in 7,299,072 RGB values. Device pixel identity was not measured.

## Comments sheet GPU sampling · 24 December 2026

A follow-up on the medium-to-large drag reduced the measured cost of the glass pass. The overall expansion rate still varies with feed contents and device state. Both 3× reference renders matched the previous implementation byte for byte. No new snapshots or cached screen content were introduced.

## Reader control compositing · 24 December 2026

The reader toolbar and navigation controls can use direct blur reductions when aligned to device pixels. Clipped controls within a resizing sheet can still use the deferred filter path. The sampled Metal frames on Mac matched byte for byte. After reconnection, three iPhone 15 Pro Max replays measured 77–78 FPS expanding the sheet. See the 24 December follow-up in VERIFICATION.md.

## Reader and comments · 24 December 2026

The reader uses the native app's safe or readable width and rounds page heights
to the nearest point. The comments field keeps its 44-point minimum and
90-point cap, then scrolls internally. The placeholder ignores touches as in
the source XIB. Growth happens in the next layout pass with no typing animation.

## History and list actions · 25 December 2026

The History simulator fixture verified trailing tap deletion on a short
entry and full-swipe deletion on a wrapping entry. The separate native
collection fixture exercises both edges, multiple actions and five row
heights. [Text actions](verification/swipe/comparison.png) and
[actions with images](verification/swipe/symbols/comparison.png) show the
same drags in UIKit and NXKit. Both edges now reveal underneath the moving
row, including during a rapid reversal. A second capture pass measured
the secondary button separately from the row, the full width of the
expanding action and [symbol bounds at 3×](verification/swipe/symbols/glyphs.png).
Some differences remain in the early reveal, caption rendering and the
return after a rejected full swipe. The native comparison covers the
collection fixture. Native ReManga History still needs a matched replay.

Reversing before release now animates the row from its expanded position
back to the moving finger. [Frame samples](verification/swipe/disarm.csv)
show four reversals before and after the change on iPhone 15 Pro Max.
This tests cancellation before invocation. Return after a handler reports
failure remains a separate comparison gap. See [device timing](VERIFICATION.md#history-swipe-pacing)
for the scripted input and measurement limits.

The History fixture shows the separators [before a swipe](verification/swipe/separators/before.png),
[with the middle row open](verification/swipe/separators/open.png) and
[after dismissal](verification/swipe/separators/closed.png). Both bordering
lines disappear and return. Native separator transition timing remains unmeasured.

## Reader page strips · 25 December 2026

The Swift reader's whole-point rounding yields zero for a 931 × 1 image
in a 430-point column. The port gives this case one physical pixel while
preserving page order and ordinary page heights. The native app's rendering
of these strips has not been compared on device.

## Collection data source changes · 25 December 2026

[Paired frames](verification/updates/frames.csv) compare a plain UIKit
list with NXKit on the same iPhone 18 Pro Max simulator. Item and section
updates, mixed changes, inline resizing, tap deletion and full swipe are
covered. In the [swipe comparison](verification/updates/swipes.png) the
columns show UIKit tap, NXKit tap, UIKit full swipe and NXKit full swipe.
Rows sample 0, 33, 67, 100, 133 and 167 ms after the update cue.

Both ports of the fixture keep the destructive button exposed during
removal. The button edge and departing tint can still differ by a few
points. The reference uses plain marker cells. The ReManga History replay
checks its own variable-height rows separately. Custom layouts, iPad and
other platform animations have no paired captures in this pass.

## Chapters download controls · 25 December 2026

The menu moves Скачать between the margins as the sort buttons collapse
and Отмена and Выбрать всё appear. Cancel reverses the arrangement.
The port follows a native stack's width and opacity behavior using clipped
button containers. The [recorded sequence](verification/updates/chapters.png)
shows both directions. The title and arrow briefly have lower contrast near
the middle of the color change. Exact clipping, easing and the surrounding
collection animation still need a matched full native app comparison.

## Chapter sort tint · 25 December 2026

Both sort directions keep the selected app tint after reader dismissal.
The inactive icon stays secondary. The assignments match the Swift source.
The [before and after captures](verification/updates/sort-tint.png) compare
the two port builds on the same simulator.

## Manga Details glass actions · 25 December 2026

Both bookmark states show just the icon, matching the Swift configuration
and a native UIKit button probe. The shared glass container is an extension
to the Swift layout. The [button captures](verification/updates/bookmark.png)
show separate resting buttons and connected glass when either is pressed.
The port draws a wider connection than the UIKit probe at peak expansion.
Full signed-in screen parity and exact menu motion remain unverified.

## Downloads tab symbol · 25 December 2026

The [Downloads comparison](verification/updates/downloads-tab.png) shows
the original port, updated port and UIKit probe from left to right. The
top row is unselected and the bottom row is selected. Both updated icons
match the measured UIKit bounds at 3×. Neighboring tab icons differ by
at most one pixel in width or height. Portable raster assets, other display
scales and the full Swift app have not been compared for this change.

## Swipe dismissal highlight · 25 December 2026

Tapping a revealed History row closes its actions without darkening
the cell or the space around Delete. The [comparison](verification/swipe/retap.png)
shows the original port on the left and the fix on the right, with the
row open, pressed and closed. This compares two port builds only.

## History Play button · 25 December 2026

The [Play button comparison](verification/updates/history-play.png) shows
the original port, updated port and UIKit with the Swift app's XIB from
left to right. At 3× the new triangle has the same height and origin as
the native sample and extends one pixel farther to the right. The circle
and tap target remain 50 points. This check covers the icon only.

## Reader Like and Bookmark · 25 December 2026

Checked the Swift reader controller, XIB, title and reader view models,
and ReManga vote request. The active Like uses pink glass, a filled heart
and the chapter count. Bookmark presents the account groups as a primary
menu. Its checkmark follows the current group, which can be tapped again
to remove the bookmark. A saved title uses the app tint and a filled icon.

The simulator exercised these states with local responses. Live account
writes and a matched native material comparison remain unverified.

## Reader bookmark menu transition · 25 December 2026

The [frame comparison](verification/updates/reader-bookmark-morph.png)
shows opening in the first two rows and closing in the last two. UIKit
comes first in each pair, followed by NXKit. The bookmark capsule and
the growing glass bubble merge. The capsule returns on dismissal. The
first group stays nearest the bottom button.

The two recordings differ in resting icon tint, horizontal inset, blur,
and the exact outline during collapse. The smaller bubble remains more
distinct in NXKit early in the expansion. The [frame measurements](verification/updates/reader-bookmark-morph.csv)
give the elapsed time for each sample.

### Color picker

The standalone UIKit reference and NXKit comparison used the same iOS 27 simulator, starting color, light appearance and touch positions. Each pair shows UIKit on the left and NXKit on the right. See [Grid](verification/color-picker/grid.png), [Spectrum](verification/color-picker/spectrum.png) and [Sliders](verification/color-picker/sliders.png).

Grid, spectrum and channel controls agree at the recorded selections. The Profile flow also supports editing hex and opacity, applying saved colors, and sampling the presenting screen. Differences remain in the sheet material and corners, symbol weight, shadows, text selection, saved-color context menu sizing, and loupe presentation. Palette storage is local. P3 and HDR display are limited by the SDR rendering path. Other screen sizes, languages and platforms have not received a full visual comparison.

The picker now uses the shared slider lens for all five channels. Compare [opacity in light mode](verification/color-picker/slider-lens.png), [opacity in dark mode](verification/color-picker/slider-lens-dark.png) and [red in dark mode](verification/color-picker/slider-red-dark.png). UIKit is on the left. Rows show rest, pickup, two pulls past the upper limit and the settled control. The last dark opacity row follows the red-channel drag. The resting ring expands, the rail stretches and thins, and releasing restores its original dimensions. Differences remain in the lens edge, resting shadow, caption contrast and how the adjacent number appears through the glass.

The [release comparison](verification/color-picker/release-comparison.png) shows UIKit, the previous NXKit build and the corrected NXKit build from top to bottom. The dark band during lowering is gone. NXKit reveals the sharp checkerboard sooner than UIKit. The [Hex Color caption](verification/color-picker/hex-tint.png) follows the changing app tint and the [stretched eyedropper](verification/color-picker/stretched-eyedropper.png) now samples the Sliders control below. Exact refraction strength in the header remains unmeasured.

#### Rotation and keyboard

The same controls now reflow into two columns in landscape. Compare [Grid](verification/color-picker/landscape-grid.png), [Spectrum](verification/color-picker/landscape-spectrum.png), [Sliders](verification/color-picker/landscape-sliders.png) and the [bottom scroll position](verification/color-picker/landscape-end.png) on the 844 × 390 simulator. UIKit is above NXKit. Both put hex below the fold on this screen and expose it by scrolling. The Spectrum marker stays visible for 33CC66.

In the [landscape keyboard comparison](verification/color-picker/landscape-keyboard.png), the active hex field sits just above the keyboard. [Dismissal](verification/color-picker/landscape-dismiss.png) restores the previous scroll range. The larger UIKit simulator has an additional persisted blue swatch. These earlier captures predate the navigation controller change below. NXKit selects the field text on focus. UIKit also supplies a checkmark above the number pad that NXKit lacks.

Rotation now moves the existing palette around the editor while resizing the controls. Both orientations retain the selected color and editing focus. The path is an NXKit design using the window timing curve. Exact UIKit motion and physical display cadence have not been compared. Untimed window resizes still switch directly.

#### Picker navigation in dark mode

Compare [the fields](verification/color-picker/navigation-dark.png), [the scrolled bar](verification/color-picker/navigation-dark-scroll.png) and [hex editing](verification/color-picker/navigation-dark-hex.png). UIKit is above NXKit. Content now blurs under the navigation bar instead of stopping at its edge. More detail remains visible through the NXKit scroll pocket. The landscape fields deliberately stand out from the background even though the native reference leaves them flush. The native fixture also has one extra saved swatch. [Public UIKit traits](verification/color-picker/presentation-levels.txt) show the picker and page sheet changing from elevated to base and back during rotation. The edge-attached sheet remains elevated. NXKit covers these cases in the sheet presentation tests.

#### Back-button history · 26 December 2026

[Held Back comparison](verification/navigation/back-history.png) shows UIKit on the left and NXKit on the right. Both show Chapters, Series and Library above the current Reader screen in the same order. Dragging to Series jumps there in a single transition. The menu also appears with just one prior screen. NXKit uses the regular menu interaction and leaves the menu open for a tap after a stationary hold. In the native simulator, releasing directly over the first row could select it. Text shading and transparency differ slightly. The custom Back item supplies its title only.
