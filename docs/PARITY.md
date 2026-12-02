# Source-port parity ledger

Reference: native ReManga working tree based on `720f8e9`; SDK base `1e613eb3`. Audit: 17 November 2026. Pixel parity is not achieved. This ledger supersedes the earlier app-local prototype description.

| Area | Current source translation | Remaining differences |
| --- | --- | --- |
| Structure/dependency | Original screen/view-model/cell basenames under ReManga; original XIBs retained; MvvmFoundation binding/collection helpers translated. Independent UIKit-only app with a pinned NXKit submodule. | Several account/auth/provider files have not been ported. XIB constraints are translated explicitly, not decoded by NXKit. |
| Root/catalog | Original four tabs, flow grid, MangaCell cover/title/badge dimensions, actual collection/diffable/search APIs, source sort/filter bar items only; tag navigation retains the source title/configuration. | UIKit chrome/material/text shaping and activation transitions need further matched capture checks. |
| Filters | Original hierarchical section snapshots, source cells, expansion, multiselect and clear/close controls. | Detent animation remains a fade prototype; scroll handoff, keyboard/tablet adaptation and exact material/corner optics remain incomplete. |
| Details | Thin source controller, full-width cover, overlaid title/aliases, palette/FluidGradient port, header cap, stats/selector/description/tags/translators/similars/chapter/comment cells. Tag pills use the source's tertiary system fill and the expand pill uses the inherited tint. No invented download navigation item. | Initial header positioning, exact gradient animation/color-space behavior, native text shaping and full HTML/CSS fidelity remain unmatched. |
| Reader | Original standalone controller owns UINavigationBar/UIToolbar; source page cells, chapter title menu, previous/next, pull-to-next, tap/velocity chrome hiding, pinch, comments sheet and paid-chapter overlay. No invented page counter or extra chapter-list navigation item. | Header intrinsic height, exact glass/symbol metrics, gesture thresholds, status-bar hiding, keyboard avoidance and authenticated actions remain unmatched. |
| History/downloads | Source list cells, continue spinner, resume directly from History, DownloadDetails chapter list, offline reader and trailing swipe deletion. | Reactive in-progress download rows/queue management and exact swipe animation/coordination. |
| Profile | Original unauthenticated groups/rows, logos and 38-point color strip; no invented bell/About/local-bookmark rows. | Authentication, account/bookmark/detail screens, alternate backends and native color-picker UI. |
| Backend selection | Persisted source popup values. Selecting an unported backend now visibly reports the missing adapter and clears ReManga content. | NewManga/MangaDex adapters are not implemented; the app never silently relabels ReManga data. |
| Cross-platform | Shared C++ UIKit screens, Apple HTTP transport, libcurl on Switch, portable symbol provider. | Switch hardware/focus/network verification; fallback icons differ from Apple's system catalog. |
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

The 17 November comparison report contains 13 reviewed native/port pairs out of 15 scenarios, each tied to capture hashes. ReaderComments and ColorPicker lack valid native counterparts and remain unverified. The Search pair predates the 29 November activation update.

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
fluid gradient when the palette returns from the asset worker. The sampling
resolution, selected colors and gradient recipe are preserved.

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
settles. Exact native displacement and the separate navigation-source
portal remain approximate. The reproduction notes are in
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
