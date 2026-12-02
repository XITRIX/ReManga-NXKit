# Missing-path decisions

16 November 2026. The previous decision to replace UIKit APIs with app-local widgets was rejected. Those widgets are removed. Missing UIKit behavior now lives in the SDK patch; application-specific dimensions, assets and routing stay in the app.

All new framework paths below are **minimum working scenario implementations**, not complete UIKit implementations. The canonical SDK tracker records them as Partial.

| Path | Implemented decision | Explicit limits |
| --- | --- | --- |
| UICollectionView/flow/diffable | SDK reuse pools, viewport materialization, data source/delegate, vertical/horizontal flow, selection, identifier snapshots, hierarchical sections. | Reload-based diffs, no arbitrary batch animations/reordering/full accessibility. |
| Compositional lists/list cells | SDK list-only sections, supplementary headers, estimated self-sizing, accessories/editing and source trailing swipe APIs. | No arbitrary compositional groups; swipe animation, coordination/RTL/accessibility incomplete. |
| Search/editable text | SDK UITextField, UISearchBar/Controller and existing tiled UITextView extended for SDL input/IME, responder ownership/events/delegates. | Append/end editing only; no selection, clipboard, grapheme deletion, secure text, full UITextInput or keyboard-frame avoidance. |
| Fonts/labels | UIFont system descriptors, native Apple faces, balanced captions, correct unlimited wrapping and attributed paragraph gaps. | Full font descriptors/Dynamic Type/NSParagraphStyle are absent. |
| Margins/guides/traits | Live built-in guides, native-probed safe-area/inherited margins, child trait overrides, interface level and forced style. | Readable width uses a documented portable measured-text policy; not Apple's complete typography system. Elevated color families are incomplete. |
| Navigation/toolbar | Source search accessory, fixed trailing groups, menus, close item and actual portable UIToolbar. | Material/geometry/animation fidelity, shared toolbar grouping and appearance objects incomplete. |
| Activity/segmented/color picker | Actual SDK components; source call sites retained. | Color picker is an RGBA-slider prototype, without Apple's grid/spectrum/eyedropper. Segmented selection uses the shared NXKit LiquidLens. The activity indicator draws eight constant-width radial blades with a sweeping opacity trail. |
| Visual effects | Source material calls use the existing portable BackdropEffectView; configured capsule radii now reach the actual material shaders. | A full UIVisualEffectView/contentView facade is still missing. Uneven material optical contours remain approximate. |
| Shape/gradient/pinch | SDK gradient and shape layers/path snapshots, trim/animations, two-touch pinch and multiple gesture targets. | Conic/path morph/dash features and exact native pinch thresholds/pair replacement absent. |
| Alerts/payment | SDK alert-style UIAlertController/actions; source paid overlay and confirmation. | Action sheets absent. Authenticated payment is not ported; unauthenticated payment reports authorization required. No test executes a purchase. |
| App dependencies | Source-shaped MVVM helpers, UIImageColors/FluidGradient ports, measured TagListView packing and HTML helper. | HTML parser supports text/bold/breaks/paragraphs, not arbitrary CSS/tables/links/attachments. The source capitalizedSentence helper covers Latin/Cyrillic backend tag names; general locale-sensitive casing, marquee scrolling and complete third-party behavior remain absent. |
| UIKit launch definition | Existing minimal link adapter in app/NXKitCompatibility.cpp. | Move default hook into SDK after accounting for legacy consumers. |
| Symbols | Native provider first; explicit consumer fallback assets for other platforms. | Authored fallback glyphs are visibly different; no claim that SF Symbols are available on Switch. |
| Network/cache | Portable application services, strict HTTPS, bounded retries, image coalescing/cache and downloaded chapter manifests. | Production cancellation, memory-pressure behavior, pause/resume/background downloads incomplete. |
| Auth/providers | Explicit unported paths, never simulated success or silently substituted data. | Web auth/secure tokens, account details, server bookmarks/likes/payment, NewManga and MangaDex require further source ports. |

Original send/reply buttons that have no bound action in the Swift source remain unbound; this port does not invent posting behavior. Native XIB files are reference authorities, not instructions to import Apple's nib format or hardcode an iPhone size.

The current cell audit follows the same rule. Profile uses the source `textWithVisibility` nil-or-empty rule, system-green currency, aspect-fit avatar binding through optional application Services, and selection only when an action exists. Shared History/Downloads cells derive their viewport and margins from UIKit, retain the source centered cover/badge alignment and template-logo tint, and do not reserve a guessed disclosure width. DownloadDetails deletion is restricted by the source selection predicate. Its digit-run chapter comparator replaces floating-point sorting to preserve labels such as `1.9` and `1.10`; full locale-sensitive nonnumeric collation remains incomplete. The final current build and unauthenticated comparison captures cover these changes; authenticated behavior remains unverified.

The settled native Profile measurement is content height 492.6667 with 48-point unauthenticated rows. The initial 496-point content/49.6667-point rows were transient; they are not a reason to insert a compensating app constant.

The Details tag translation assigns `UIView.backgroundColor` on `TagView`, as
the Swift implementation does. Regular tags use `.tertiarySystemFill` and the
expand tag uses the semantic `.tintColor` (`UIColor::tint` in NXKit). The earlier
port stored both colors in a plain button configuration, which resolves to a
transparent fill in its normal state. The tag layer supplies the continuous
corner curve and clips the content, matching the source `TagView`.

NXKit starts preparing the two-member glass SkSL program in the background
when the first container is created, using the same path on all platforms.
ReManga's iPhone profile identified the compilation hitch in shared code.
NXKit also reuses rasterized native symbols during layout. ReManga prepares
image pixels and the Details palette in the existing asset workers.
The cover can appear before its gradient palette is ready. Cache, view and
gradient updates stay on the main queue, and the Details controller ignores
palette results from superseded cover requests.

The kaiHEN build uses libounce and OunceVK through the Switch 2 toolchain.
It shares NXKit's SDL and Graphite/Vulkan code with the original Switch
target and keys its shader cache to the Switch 2 driver. The Switch 2 NRO
includes Inter in four weights and uses ReManga's authored portable
symbols. The embedded Mozilla CA bundle supplies libcurl's trust roots
for HTTPS.

Nintendo Vulkan presentation uses a GPU copy when the swapchain cannot be
sampled or used as a Graphite input attachment. Each swapchain image has
its own render texture and semaphores in that path. This supports OunceVK's
transfer-only presentation path while retaining backdrop sampling on the
render texture.

Switch 2 uses a 1280×720 logical SDL window for layout and input. libounce
selects the native handheld drawable and a 1920×1080 drawable in TV mode.
NXKit derives the raster scale from the active Vulkan extent. ReManga mounts
the NRO's RomFS before launch so typography and HTTPS can open bundled assets.

Shared label fitting checks the proposed pixel-aligned width against the
SkParagraph line layout. When a frame is shorter than its text, drawing
begins with the first line and the frame clips the bottom of the block.
For centered text, shared label drawing distributes font leading above and
below the glyphs. Switch 2 reads bundled fonts into owned buffers because
Skia's filename loader uses memory mapping and Horizon disables it.

The Horizon Skia recipe enables its bundled WebP decoder. This lets remote
WebP covers use the same validated image-data path as JPEG and PNG, including
responses that advertise `application/octet-stream`.

The NXKit Switch baker renders offscreen cases for the shared toolkit and
exports a Vulkan cache, runtime-effect catalog, and Graphite pipeline keys.
The seed fingerprint excludes ReManga source and assets. ReManga can opt
into a separate coverage run using its offline UI fixture and isolated
storage. That run replays the bundled keys and reports runtime misses.

## Simulator parity pass, 2026-11-16

This pass follows the original Swift/XIB responsibilities and UIKit calls. The
Description expand control and Reader title now use the original legacy UIButton
path instead of a plain configuration. NXKit gained working setTitle/titleForState,
normal-state fallback, nil configuration preservation and titleLabel font lifetime.
The Chapters menu follows the source's hidden spacer groups: Download leads in
normal mode; Cancel leads while Select All and Download trail during editing.
Chapter fitting includes the source's visible icon/progress content. No fixed
56-point row, selector subtraction or header offset was added to imitate a
potentially transient native fitting result.

UIKit omissions are implemented in the SDK. Sidebar section margins/spacing,
inline navigation scroll association, collapsed search clipping, list accessories,
rejected-touch cleanup, toolbar spacing/overflow and large filled-button corners
were corrected from native evidence. Toolbar overflow is a minimum implementation
for trailing groups separated by flexible space; arbitrary custom-view menu
representations, priorities and full joined-background behavior remain Partial.

Sheets have portable detents, custom resolvers, live safe areas, grabber, floating
material, outside dismissal and a header drag path. Native custom-detent geometry
is measured. The sheet transition deliberately uses a **fade prototype**: live
detent changes previously replaced the slide transform and cancelled presentation.
Fade keeps transition ownership independent from layout. Native slide motion,
scroll-to-sheet drag handoff, keyboard avoidance, tablet adaptation and exact
material/corner optics remain incomplete. The original contentSize Combine
subscription is translated by a lifetime-bound main-thread CADisplayLink observer;
the app still calls sheet detents/animateChanges/invalidateDetents and derives
height from current content, margins and button bounds.

ReManga comments use the source adapter's two-stage HTML import sequence. Escaped
markup is decoded before the attributed-text import, avoiding literal HTML tags
in the Reader comments. The portable importer still supports a limited formatting
subset; full Foundation HTML/CSS import is not implemented.

The original RGBA color-picker prototype remains intentionally incomplete. Native
ReaderComments and ColorPicker reference captures could not be obtained reliably
with the current headless Simulator inspection path; their parity is unverified.
All continued testing after the user's steering is Simulator-only. The later request separately authorizes refreshing the iPhone installation, without physical testing.

Maximum-height sheets use a private opaque semantic background and identity transform, selected from the live maximum detent. Smaller sheets retain floating glass. Sidebar multiselect reserves the standard 44-point leading slot, uses regular-weight unchecked symbols in tertiary ink and selected inherited accent, and starts separators at the actual content margin. These corrections are shared UIKit behavior and are covered by focused regression executables; there are no ReManga-specific dimensions in the SDK.

UIButton uses the inherited drawing environment and updates its configuration from the existing trait, tint and control-state callbacks. The original source-port changes are part of NXKit beginning at `be5081a`.

The shared navigation bar consumes accessory height from the bottom row first and uses that order for scroll settling. The large-title transition follows its own row height. The shrinking search capsule clips its centered, full-size contents. The viewport bounds also limit the hit regions.

In a navigation bar, search uses the visible fraction of its row to resize the capsule and bottom padding together. The same fraction drives field-content opacity in both scroll directions, with zero opacity when half the row remains.

Push and pop temporarily place each live search bar on its screen's title carrier. That carrier supplies the slide and reveal mask for both timed transitions and reversible edge swipes. After settlement, the visible search bar returns above the glass for normal hit testing.

The mounted search field animates into the inline navigation row on activation without replacing the text input view. The navigation controller freezes its ordinary collapse calculation while search is active and resumes it on dismissal. The glass X dismisses search and the inline clear icon only edits the query.

The active search field and X use the same glass container. The clipped editable field is a child of its glass, so foreground drawing follows the same transform as the material. The backdrop opacity animates independently of the field's contents. The X continues to use UIButton's glass tracking.

An empty text field sizes its placeholder backing image to the text. The
label clips at the presented bounds and keeps the raster at its original
scale as the field width animates. On iOS, the display link paces animated
frames. The software timer continues to service idle frames, and the uncapped
profiling override stays inside the renderer implementation. Search focus takes
220 ms and dismissal takes 260 ms.

The top and any enabled soft bottom scroll-edge effects extend their blur and fade 12 points into the content. The viewport clips that extension, while actual chrome geometry still determines activation and layout.

Active navigation search ends the top soft pocket at the top of the search row. The status-bar area can still blur and fade, while the row retains its scroll inset and its glass samples the content directly.

Search dismissal uses the active scroll view's adjusted top. At the top, the large title and search row expand with the content. After scrolling, dismissal preserves the content offset and restores the inline title, honoring an explicitly pinned search row.

Compact landscape navigation separates the floating bar region from the
rectangular content safe area. NXKit calculates this region from the current
window's hardware insets and corner radii, the container's traits and safe
area, and the usual glass control dimensions and margins. The corner's
diagonal supplies the vertical clearance and each end capsule aligns to its
own outside edge. Square windows, partial-window containers, and platforms
with rectangular insets alone use the regular safe-area layout.

Plain and grouped collection rows retain full-width frames. Their content and
layout margins account for the part of the side safe area that the scroll view
hasn't already applied. Safe-area inheritance uses the parent bounds origin so
a scroll offset applies its inset once.

When a window has no system top inset, the shared navigation controller uses
the navigation bar's standard 16-point edge margin to leave room for pressed
glass buttons. The margin belongs to navigation chrome, and the child scroll
inset follows the bar's lower edge. Existing clearance from the container or
sheet grabber satisfies the margin. The rounded-landscape rule takes precedence.

Scroll indicators use their own inset policy. UIKit computes accessory insets
by edge and combines them with explicit indicator insets. NXKit projects the
window's hardware insets into each viewport, retains top and bottom clearance
for the vertical track, and lets nested horizontal indicators move behind
floating chrome. The Details recommendations carousel is pinned to the list
row edges, as in the Swift reference. Its explicit horizontal content and
indicator insets are the row margins beyond its safe area.

When touch smoothing hands off to scroll motion, the shared scroll view
lets that motion control the indicator fade. Slow releases that keep following
the final touch position fade when the follower settles.

## iOS resize and foreground geometry

Use the native window's bounds, safe area, and scale as the geometry input. SDL keyboard notifications leave the root frame alone when the application supplies no keyboard-avoidance rectangle. During UIKit’s size transition, SDL forwards the coordinator and NXKit lays out at intermediate sizes sampled at each display link target timestamp. Metal schedules presentation for that timestamp. The renderer skips a tick if the GPU is busy and samples the current time when it can draw again. Scene activation and transition completion use the live window model. Shared UIKitCore resolves pending safe-area insets before a layout margin read, including reads from inside a parent layout callback. The Catalog column rule and Details sizing remain driven by their source controllers and cells.

A container can call `layoutIfNeeded()` on a descendant before the window's layout walk reaches its host views. Shared UIKitCore refreshes pending safe areas from those ancestors in hierarchy order before laying out the descendant. This lets the first Details fitting pass use the current viewport and the current insets together. Shrinking can still trigger a second pass when the collection's automatic horizontal scroll inset changes after updating content size.

The first iPhone capture found valid Metal drawable sizes on every acquisition. The opt-in frame trace joins display callbacks, collection fitting, drawable acquisition, GPU execution and presented times. The Graphite raster-path control gave no pacing improvement in that replay.

The follow-up Metal capture showed that resizing the drawable pool while CPU and GPU work overlapped discarded queued frames. Keep one drawable size during the transition. Derive its width and height from the geometric means of the start and end viewport dimensions, with a temporary density cap of 1.75 samples per point. NXKit lays out and draws the sampled intermediate viewport into this backing. Core Animation maps it to the animated native bounds. Native density returns after the transition and pending presentations settle.

Use the recent measured latency from a display callback to its actual presentation to predict the next intermediate viewport. Present drawables as soon as Metal finishes. A drawable can occupy the layer pool even after its command buffer completes. Count outstanding presentations and skip acquisition when both submission slots are in use after layout. A vertical compositional list now reports that it fits its viewport width, keeping the previous content size from temporarily enabling horizontal safe-area insets during a shrink.

Use the Metal display link for the first active render within 750 ms of
restoring the native backing on iOS 17 and later when the display supports
more than 60 Hz. The link supplies the drawable and presentation goes
through the Metal command queue. Keep that pacing source until activity
settles. A new resize or scene activation change invalidates the link and
releases any queued drawable. The existing display clock continues to drive
live rotation geometry.

## iOS image decoding

The installed validation archive supported WebP and omitted JPEG and PNG. Keep the existing Skia decode path first. On iOS, fall back to Skia's ImageIO image generator when the encoded bytes fail to rasterize. This covers downloaded artwork and bundled images through the same `UIImage` path and keeps layout and network handling portable.

## Search Cancel and segmented selection

The SearchBar Cancel glyph moves with its button material during a press.
The segmented control treats the dragged lens position and the committed
selection as separate state. The lens follows the touch and interpolates
between segment widths. A touch that starts on an enabled segment keeps
driving the lens horizontally outside the row and clamps at the end segment
centers. Release commits the enabled segment under the projected lens.
System cancellation restores the last committed selection. While held,
the lens expands by 24 points horizontally and 16 vertically around its
center without resizing the row. The resting lens uses a fill without an
optical rim. NXKit exposes the native color name as
`UIColor::_controlForegroundColor`, preserving the underscore from the
private UIKit API. The resting tint resolves using style and contrast, and a
custom selected segment tint takes precedence.

Segmented labels and images use the same presentation-layer aperture mask
as the TabBar. The regular row draws outside the aperture. The selected row
supplies stationary foreground content for the lens to sample and refract.
The model still commits only on release. Custom selected background images
use the component's state-based artwork path.

The segmented control lifts when predominantly horizontal movement reaches
the pan threshold or a stationary contact reaches 180 ms. Before either
recognizes, the enclosing scroll view can take a vertical pan even after
responder admission. A tap on another segment commits on release, then uses
the shared TabBar travel spring and LensView lift and lowering. The lens
begins lowering near arrival. Width, height, and refraction share its
display clock. Gesture capture seeds the same travel spring from the current
presentation center. Pointer updates retarget the running spring, then switch
to direct tracking once it catches the touch. A release during travel
retargets the spring to the committed selection before landing.

The resting SearchBar Cancel uses the standard medium `xmark` at large
symbol scale through NXKit's symbol provider, with a vector fallback when the
provider has no image. A wide navigation search row uses 20-point insets
from the safe area instead of the narrower row's 16-point default. NXKit
selects the wide default at 414 points of available width outside compact
height. Container-provided layout margins can increase either inset.

### Glass menu self-reflection

The NXKit submodule renders the menu's own foreground through a transient
rounded optical pass during presentation and dismissal. It shares the live
panel geometry and the existing foreground blur. The regular backdrop and
event routing stay independent of this visual pass.

The Glass menu starts with a short ease-in and settles its foreground blur
separately from the ink fade. The menu's isolated material pair has eight
additional points of blend spacing while it morphs.

### Glass menu foreground lensing · 3 December 2026

Apply a Gaussian blur before the shared signed-distance lens equation
displaces the menu foreground in a single sampling pass. Drive height separately from displacement and
retain the current lens state when closing interrupts opening. Use the
observed native presentation curves and AnimationKit size scaling for those
optical properties.

### Glass material during menu handoff

The isolated menu pair keeps its original signed-distance union. The
returning bulb adjusts its width and height relative to the source and
menu sizes. During the fade, shared coverage retains the opacity of an
underlying member when it covers a point more strongly than the blended
field. The material handoff uses that coverage in both renderer paths.

### Navigation foreground during a menu morph

The carrier still transforms its glass geometry. During foreground
rendering, clip to that geometry and compensate for the carrier's
horizontal compression and translation. Apply Gaussian blur to the ink
in screen points and clear the transition state when the source returns.

### Separate navigation glass and symbol opacity

Fade the shared carrier's glass on the handoff clock and apply a separate
opacity to its foreground pass. The glass remains part of the same
container union during the morph.

### Material geometry during the navigation menu morph

Resolve the carrier's body, corners, rim, and backdrop sampling from a
temporary material frame. The same frame clips the foreground during the
transition, independently of the navigation bar's layout geometry.
