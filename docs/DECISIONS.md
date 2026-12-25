# Missing-path decisions

16 November 2026. The previous decision to replace UIKit APIs with app-local widgets was rejected. Those widgets are removed. Missing UIKit behavior now lives in the SDK patch; application-specific dimensions, assets and routing stay in the app.

All new framework paths below are **minimum working scenario implementations**, not complete UIKit implementations. The canonical SDK tracker records them as Partial.

| Path | Implemented decision | Explicit limits |
| --- | --- | --- |
| UICollectionView/flow/diffable | SDK reuse pools, viewport materialization, data source/delegate, vertical/horizontal flow, selection, identifier snapshots, hierarchical sections. | Reload-based diffs, no arbitrary batch animations/reordering/full accessibility. |
| Scroll-view edge bounce | Shared NXKit enables bounce by default along axes with scrollable content. UIKit-shaped global and per-axis opt-outs are separate from short-content dragging settings. Long menus inherit these defaults. Catalog Filters carries forward the native XIB's explicit opt-out. | Existing scroll physics supplies the resistance and return. |
| Compositional lists/list cells | SDK list-only sections, supplementary headers, estimated self-sizing, accessories/editing and both list swipe providers. Installing a list layout gives empty and short collections vertical bounce by default. Explicit scroll-view settings take priority. | Arbitrary compositional groups, locale-driven RTL and swipe accessibility remain open. |
| Search/editable text | SDK UITextField, UISearchBar/Controller and existing tiled UITextView extended for SDL input/IME, responder ownership/events/delegates. | Append/end editing only; no selection, clipboard, grapheme deletion, secure text, full UITextInput or keyboard-frame avoidance. |
| Fonts/labels | UIFont system descriptors, native Apple faces, balanced captions, correct unlimited wrapping and attributed paragraph gaps. | Full font descriptors/Dynamic Type/NSParagraphStyle are absent. |
| Margins/guides/traits | Live built-in guides, native-probed safe-area/inherited margins, child trait overrides, interface level and forced style. | Readable width uses a documented portable measured-text policy; not Apple's complete typography system. Elevated color families are incomplete. |
| Navigation/toolbar | Source search accessory, fixed trailing groups, menus, close item and actual portable UIToolbar. | Material/geometry/animation fidelity, shared toolbar grouping and appearance objects incomplete. |
| Navigation on short lists | Reserve vertical room for whole accessory rows at rest using the content height, viewport, and live insets. Their presentation follows the elastic offset while the spring returns to the fitting height. Search collapses first, and explicitly pinned search keeps its reservation. | The title-only fit rule follows the requested behavior. UIKit's measured borderline case settled with both rows collapsed. |
| Scroll pocket during elastic collapse | Read the visible bar when resolving top-edge occlusion. Preserve the resting scroll inset, any additional safe area, and the soft gradient's normal extension. | The adjustment applies to the selected navigation screen's top pocket. |
| Navigation layout during scrolling | Invalidate accessory layout on an offset change and arrange once after updating the bar frame. | The physical Profile replay found similar presentation rates before and after the change. |
| Activity/segmented/color picker | Actual SDK components; source call sites retained. | The shared picker owns grid, spectrum, sliders, saved colors and sampling. Segmented selection uses the shared NXKit LiquidLens. The activity indicator draws eight constant-width radial blades with a sweeping opacity trail. |
| Visual effects | Source material calls use the existing portable BackdropEffectView; configured capsule radii now reach the actual material shaders. | A full UIVisualEffectView/contentView facade is still missing. Uneven material optical contours remain approximate. |
| Shape/gradient/pinch | SDK gradient and shape layers/path snapshots, trim/animations, two-touch pinch and multiple gesture targets. | Conic/path morph/dash features and exact native pinch thresholds/pair replacement absent. |
| Alerts/payment | SDK alert-style UIAlertController/actions; source paid overlay and confirmation. | Unanchored action sheets use the shared SDK presentation. Confirmed purchases require a token and a successful billing response. Tests use simulated billing. |
| App dependencies | Source-shaped MVVM helpers, UIImageColors/FluidGradient ports, measured TagListView packing and HTML helper. | HTML parser supports text/bold/breaks/paragraphs, not arbitrary CSS/tables/links/attachments. The source capitalizedSentence helper covers Latin/Cyrillic backend tag names; general locale-sensitive casing, marquee scrolling and complete third-party behavior remain absent. |
| UIKit launch definition | Existing minimal link adapter in app/NXKitCompatibility.cpp. | Move default hook into SDK after accounting for legacy consumers. |
| Symbols | Native provider first; explicit consumer fallback assets for other platforms. | Authored fallback glyphs are visibly different; no claim that SF Symbols are available on Switch. |
| Network/cache | Portable application services, strict HTTPS, bounded retries, image coalescing/cache and downloaded chapter manifests. | Production cancellation, memory-pressure behavior, pause/resume/background downloads incomplete. |
| Auth/providers | Re:Manga email login follows the Swift endpoints. A successful current-account request supplies the profile. Apple builds store the access token in Keychain. Portable builds keep it in memory for the session. | Social login, chapter likes, NewManga and MangaDex remain separate source ports. |

Original send/reply buttons that have no bound action in the Swift source remain unbound; this port does not invent posting behavior. Native XIB files are reference authorities, not instructions to import Apple's nib format or hardcode an iPhone size.

The current cell audit follows the same rule. Profile uses the source `textWithVisibility` nil-or-empty rule, system-green currency, aspect-fit avatar binding through optional application Services, and selection only when an action exists. Shared History/Downloads cells derive their viewport and margins from UIKit, retain the source centered cover/badge alignment and template-logo tint, and do not reserve a guessed disclosure width. DownloadDetails deletion is restricted by the source selection predicate. Its digit-run chapter comparator replaces floating-point sorting to preserve labels such as `1.9` and `1.10`; full locale-sensitive nonnumeric collation remains incomplete. The final current build and unauthenticated comparison captures cover these changes; authenticated behavior remains unverified.

The settled native Profile measurement is content height 492.6667 with 48-point unauthenticated rows. The initial 496-point content/49.6667-point rows were transient; they are not a reason to insert a compensating app constant.

Both glass surfaces sample one clock with measured opening and return curves.
The source moves toward the menu's resting center as the menu grows, with
the control's layout fixed. The opening settle carries its current velocity
into a damped spring.
The menu fades into its round endpoint at the presenter's live center after
the elongated return. Standalone buttons reuse the glass container's shape
union when the source fits its viewport. Button foreground draws after the
menu backdrop using its existing layer transforms and ancestor clips. An
explicit layer mask keeps the source in its original compositing order.
Glass-backed controller and compact-panel transitions reuse the same
sampler and animate temporary material surfaces. They restore both view
backdrops, clipping, and artwork at completion.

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

Details combines the fluid gradient's base and highlight blobs in the paint
before blurring. Its broad Gaussian blur uses a smaller intermediate when
the source transform allows it, preserving the displayed blur radius and
the renderer's device-space sigma limit. The palette, animated poses,
background bounds, and live glass above it use their existing paths.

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

The original simulator pass could not capture ReaderComments or ColorPicker.
The later standalone UIKit color reference covers the picker independently.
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

During the menu handoff, the window overlay composites the navigation
carrier's foreground after the paired backdrop layer. The carrier keeps
its own clipping, fade, and blur. This keeps its symbols out of the
backdrop sampled by the pair.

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

### Menu touch delivery and deferred items

Each menu scroll view has a passive glass touch observer. The list retains
pan recognition and cancels row tracking when scrolling begins. The glass
receives movement and release through the observer for the same contact.

The window hands the source contact to the presentation after source
tracking ends. The menu can continue highlighting and selecting rows while
Glass presentation fades the source. A scroll view owns the pan when the
menu exceeds the viewport.

The cached deferred element owns one provider result across copies of the
menu. Each presentation resolves its visible deferred rows and applies
completion on the main queue. A deferred element with an uncached provider
requests fresh items when the containing menu is presented.

### Menu glass input, display density, and stacking

The presentation forwards the tracked pane touch to the shared Glass
interaction spring and applies the same render transform to the foreground.
The pane retains hit testing and releases the spring when its scroll view
takes the pan.

Scale the runtime foreground refraction pass in device pixels. Convert
shader coordinates to points for lens distance and map the displaced sample
back to the pixel grid. The blur radius and sample padding use the same
conversion.

Keep the navigation source and menu material in their original glass
container for geometry and blending. Draw the isolated pair in the window
overlay before menu ink, using the search field and the rest of the
navigation bar as the backdrop.

### Contact light and menu row motion

Shade the contact light in the standalone and grouped Glass passes using
the same point-based falloff. Widen it and lower the peak as the touch
travels. Inverse-map the touch through the current visual deformation so
the highlight stays under the finger.

Use the shared drag spring with the menu pane's press inflation disabled.
The menu's pull depends on both displacement from the starting contact and
distance beyond the resting pane. A trailing navigation menu keeps its
trailing alignment as it narrows under a vertical pull. Retarget the row
capsule from its current presentation position with a short ease-out. Row
activation still follows the touch and scroll arbitration.

### Outside touches during menu presentation

The menu retains responder delivery for the outside contact. The window
includes the underlying pan recognizers from the original touch-down.
Their normal recognition and scroll policy determine when the pan begins.
The menu starts dismissal at recognition and the same contact continues
scrolling underneath.

### UIViewController presentation geometry and transitions

The presentation controller owns the target frame and safe area. The cover
transition moves the backing layer on a separate animated property so sheet
detents can continue to resolve during presentation and dismissal. Custom
interactive transitions use the existing reversible layer timeline.

A contextual presentation uses the nearest controller that defines a context.
A popover keeps its public configuration when it adapts to a sheet. The active
presentation controller owns the mounted chrome. The shared runtime resolves
zoom and popover anchors from attached NXKit views and the navigation bar's
current control, including when a bar button has no custom view.

Presented controller traits are derived from the presentation style before
applying explicit overrides. UIKit's measured background ramps live in
`UIColor` so cells, navigation content and ordinary card subviews resolve
the same level-dependent colors.

A pull below the lowest detent updates the presentation layer offset. It
keeps the card's frame, safe area and scroll viewport independent of the
pull. Scroll view coordination consumes only the vertical travel the card
uses and keeps one recognizer active through the handoff. Floating sheet
bottoms use the current window radii, visible margins and sheet scale.
Application-specified corner radii still apply uniformly.

A zoom presentation owns suppression of its source until dismissal. The
source stays in layout, and ordinary view zoom uses immutable renderer
snapshots during the animation. Navigation zoom and navigation-item popovers
keep the full source platter and moving panel in the same glass container.
They share UIMenu's motion sampler and isolated glass pass. A view-anchored
popover without that glass carrier scales its panel and arrow together from
the source rectangle.

Sheet layout writes the logical bounds and position independently of the
floating transform. A detent animation interpolates the viewport, inset,
corners, and glass-to-solid material together. During a drag, the appearance
follows the current height between the highest shorter detent and full
height. Passive glass touch tracking leaves controls and scroll views in
charge of their gestures.

A navigation popover uses the model anchor for layout and maps the glass pair
through the source's presentation coordinates. It takes the content snapshot
before advancing the morph and grows around the travelling center. The
shared platter and controller content use the same pane frame.

Swipe release drives the live detent height and pull offset from a single
display link. A second pan takes over at the sampled position, including
through a scroll view when it hands off at the top. An explicit
`animateChanges` call can take over from a pending swipe settle.

The sheet's glass is the mounted presentation view. It owns the controller's
view, the solid fill and the grabber. They share its transform and rounded
clip. The controller still owns content layout and logical safe-area insets.
At full height the glass host stays mounted and its optical pass fades out.

Direct and embedded-scroll pans feed the existing glass contact while
their travel moves the floating sheet. Ending contact, dismissing the
sheet, or reaching the large detent releases the spring from its current
pose. The spring continues while the backdrop fades.

Once a scroll pan gives vertical travel to the sheet, the scroll view
continues sending vertical samples if the finger reverses direction.
Upward travel first brings the sheet back onscreen, then expands it to the
available detent. The scroll view receives the remaining travel.

The navigation glass morph keeps each member's local position when the
shared material pass contains only the source or only the popover. The
pass may draw the source while its live copy is suppressed. A popover
presented from navigation glass uses glass for standard system backgrounds
and hands the moving material off to the live layer at rest.

### Floating sheet flex

Use the automatic UIKit sheet settings for the mounted glass host. Measure
drag travel from the touch-down position and scale so movement of the card
does not subtract from the drag. The current glass coordinates still place
the contact light. In-bounds travel contributes one quarter as much stretch
as travel beyond the edge. The panel's own acceleration contributes to its
deformation independently of touch travel. NXKit estimates that acceleration
from panel geometry and carries its existing spring state through release.

### Collection layout during sheet resizing

Width-driven lists keep their measured row layout through height-only
viewport changes. They still update which rows are visible and keep the
normal scroll geometry and offset handling. Custom section providers continue
to receive the current viewport height. Reader Comments also reuses measured
heights for the same comment model when another page arrives or a reply is
expanded. Changes to fitting width or traits trigger remeasurement.

### Floating sheet backdrop rendering

Evaluate each blur reduction at shared bounds so its atlas tile and the
next reduction can reuse the same result. Apply the filter to the current
backdrop before compositing it through the rounded sheet clip. The filter
keeps its existing content scale, blur taps, material parameters, and
contact position. The sheet's interactive transform still drives its glass
and content together. Shading skips rim, refraction and lighting work when
those contributions evaluate to zero.

Keep the deferred reduction graph when only the sheet's contact uniforms
change. Key it by the capture and reduction parameters, and build a
separate graph whenever the filter embeds a frame-specific source. Bound
each capture and reduction by its input's finite support. Compare the
window's effective appearance when polling platform traits so an override
responds to real environment changes without repeating the same notifications.

Load comment avatars when their cells mount and share the placeholder image.
The collection still uses the normal cell layout for fitting. Offscreen
measurement does not start image loading, and detaching a reused cell
invalidates its pending avatar callback.

### Email sign-in and bookmarks

The account flow uses the reference's email choice and UIKit alert
structure with username and secure password fields. The HTTP transport
keeps credentials and bearer headers on the Re:Manga API origin, blocks
redirects for those requests, and retries only reads. Sign-out clears
the account and invalidates pending account responses. The library file
continues to preserve older data. Server bookmarks are fetched and
modified with the signed-in account instead of populating that file.
Apple stores the access token in Keychain. Other platforms keep it in
memory for the current process until a secure storage backend is available.

Use the reference Profile Details and Bookmarks layouts and the existing
MangaCell. Bookmark filtering uses the navigation item's trailing group
because NXKit does not yet expose the source's bar-item hidden property.
The reference's zero-height supplementary filter header does not participate
in layout. On successful writes, Details updates the selected status from
the requested server operation. The list reloads when it reappears.
The collection's internal content wrapper passes touches through gaps
and noninteractive cells to its background views, so the cover controls
can receive input. The grid's final delegate-sized row retains minimum
interitem spacing, as measured in the UIKit bookmark layout.

### Purchased chapter access

Match the Swift client's session behavior for chapter listings and online
page metadata, including downloads. The list continues to honor the
server's `is_bought` field. Guest reads remain available and a title reloads
its chapter list when the account changes. The transport keeps the bearer
on the Re:Manga API origin. Image requests use the returned page URLs.

### Live bookmark badge blur

Catalog and Bookmarks use ordinary `UIBlurView` badges. UIKitCore starts
compatible collection subtrees with a bounded sample of the current
compositor target, then tracks subsequent drawing in a smaller target in
the same order. Each badge includes previously painted content under its
Gaussian kernel. The view and its text composite at display density.
This keeps the per-badge reads off the full-size drawable. Subtrees that
require custom compositing use the ordinary live blur path.

A small group can rasterize its reduced backdrop when Graphite reports a
pending clear that exactly describes the current target and the subtree's
images can draw on the CPU. The group paints the current scene into that
backdrop as part of the frame. Only the filtered patches are uploaded. An
arbitrary prefix or GPU-only input keeps the GPU-backed path. This applies
in shared UIKitCore and requires no ReManga-specific geometry or assets.

### Simulator Metal pipeline preparation

ReManga's Simulator build uses the offline NXKit shader catalog by default
when its renderer ABI matches and the Metal toolchain is installed. Fresh
Catalog, navigation, and Reader Comments captures extend the shared catalog
with the states those screens need. Simulator Metal loads compiled libraries
and creates pipeline states as screens use them. `REMANGA_METAL_CACHE`
allows explicit enable or disable on Apple builds.

Apple renderers use UIKitCore's existing bounded compiled SkSL cache.
Identical effects reuse the compiled program while their uniforms and
live backdrop inputs still come from the individual view each frame.

Reader Comments publishes appended rows in small batches on the main queue
so layout can run between batches. A page append preserves mounted rows
and their index paths while invalidating the layout for the new items.
Reply insertion and other list changes still apply as a complete snapshot.
Snapshot duplicate validation uses a temporary hash set when the identifier
is hashable. Equality-only identifiers retain their existing behavior.
Details measures the full description
with a hidden label so measuring it leaves the visible four-line label
in its current layout state. Simulator text preparation warms CoreText's
fallback for Chinese, Japanese, and Korean on a background queue, using the
same font manager and fallback rules as rendering.

### Gamepad focus

Directional focus uses the current item's projected footprint and the
geometry of eligible views in the active presentation. A collection can
reveal a mounted cell as focus crosses its visible edge. Confirm follows
one responder press sequence, so moving focus and making a selection remain
separate operations. The TV idiom uses elevation and component-specific
highlighting. The outline remains available for focus on other idioms.

ReManga remembers focus on browsable collections, excludes informational
rows where a screen has no row action, and allows controls embedded in
those rows to receive focus. Reader page images use the scroll view as
their directional target. ReManga gives the root Back action a route to its
tab bar. Navigation pushes and presentations retain their normal Back actions.

Switch supplies the TV interface idiom for controller navigation. The tab
controller uses the existing bottom Liquid Glass bar and keeps icon layout,
titles, material, and content insets. Focus selects a tab. Up or Confirm
enters the selected child. L and R use normal selection and delegate
callbacks and skip disabled tabs. A shoulder switch focuses the destination
content even when it started on the bar. An empty destination clears the
outgoing focus. Directional entry to the tab bar uses its selected item.
Moving Up into the navigation bar uses the source side when both item groups
are available. A lone leading or trailing group is reachable from either
side. Horizontal movement inside both bars uses the individual controls.

The focused cell grows in the layer renderer. Its frame, content bounds,
and focus geometry remain fixed. Horizontal growth is limited by the
viewport width so full-width rows can lift without clipping their text.
Focused items render after siblings in their layer container. Layout, hit
testing, viewport clipping, and presentation boundaries keep their existing
semantics. The selected tab uses a bright lens face while it has focus.
Buttons, navigation items, and menu rows use a bright face and contrasting
ink, with the menu highlight contained within the row.
Details uses its collection delegate to admit selectable chapter rows.
Embedded controls, including individual tags and Expand, remain eligible.
Directional focus reveal samples the real content offset through an ease-out
animation. Repeated input retargets from the current offset. Explicit focus
restoration uses its immediate offset when needed. Menus retain their
original presentation and Back restores the row that opened a submenu.

Details uses NXKit's natural controller tracking mode. A held direction
scrolls through passive sections until an eligible item becomes fully
visible or the scroll reaches its edge. The collection can hold focus
while crossing a long gap, including when the next eligible cell has
not been mounted yet.

### Image cache maintenance at launch

The services constructor snapshots downloaded chapter IDs and queues eviction on
the existing worker pool. Image reads and downloads use the same once flag so
eviction finishes before workers access payloads. Catalog requests, layout and
presentation can proceed independently. Only an over-budget cache needs the
download manifests and modification times. Read each eligible timestamp once
before sorting to avoid filesystem calls inside the comparator.

### Parallel Catalog and profile restoration

Use the stored bearer token for Catalog and search as soon as services have
loaded it. The profile request runs independently. Profile delivery within
the same account generation resolves bookmark names on existing cell models.
A session change invalidates pending requests and reloads the list. A 401
also signals sign-out when the profile has not arrived yet, allowing a guest
request to replace the rejected request.

### Catalog scrolling and pagination

Preserve the visible cells when the deduplicated Catalog models extend the
current snapshot with an identical prefix. Replacements, removals and
reordering still apply the whole snapshot. Request the next page when less
than one viewport remains, matching the collection's lookahead. The shared
NXKit blur renderer accepts the built-in collection cell layer because its
focus transform uses ordinary canvas operations. The existing checks for
custom drawing, masks and opacity still apply to the subtree.

## 2026-12-25 Live navigation transitions

Both mounted controllers can present new data throughout a swipe, including
while the user holds the gesture still. The previous controller receives
its existing appearance callback at swipe start. The transition does not
trigger an extra network request or retain page images across frames.
Draw both pages directly at the destination canvas scale during a push,
pop or interactive return. The earlier 1.5× intermediate softened type
and artwork on a 3× display. The card still clips to the window corners
and uses animated color alpha for the dimming fill. Moving the page changes
its position without changing the sampling density of its contents.

## 2026-12-23 Glass tint during menu and zoom transitions

Use the existing morph progress to resolve one tint for the source, moving
button glass and presented pane. An untinted endpoint fades the other hue
to zero coverage. The temporary rendering override keeps each member's
interaction and shape independent and leaves configured effects intact.
Group material selection uses the same tint as the shader. This prevents
the shrinking button from retaining accent priority over a neutral menu.

## 2026-12-23 Navigation glass above scrolled content

Clip the top pocket's backdrop pass to exclude the live glass outlines of
leading and trailing bar items. Resolve both the host and the item through
their presentation layers so the cutout follows movement. Keep the existing
content fade and the glass material's own optical processing.

## 2026-12-23 Status bar tap

The iOS backend forwards the system scroll-to-top gesture through a
transparent native receiver that ignores ordinary touch hit testing.
UIKitCore selects the active controller's top-edge content scroll view.
It animates the vertical offset to the live container minimum, which
includes the space needed to expand collapsed navigation accessories.

## 2026-12-23 Repeated tab taps

A user reselecting a tab performs one action after delegate approval.
A deeper stack pops to root. A root or plain tab uses the status bar's
top-edge scroll action. Programmatic selection and dragging the indicator
back to the original tab preserve the stack.

## 2026-12-23 Status bar touch filtering

The system scroll callback carries no location. A passive iOS window
recognizer compares the contact origin with the current status bar frame.
Suppress a simultaneous system scroll during an app touch and for 80 ms
after release. An observed new status bar contact clears that interval.
Tab reselection bypasses this platform filter.

## 2026-12-23 Manga details row interaction

Use MangaDetailsViewModel::shouldSelectModel for row highlighting,
selection, focus and Select All. Only chapter rows have an action on the
outer collection. Require a reader callback in reading mode and retain
the existing unlock and progress checks for downloads. Embedded controls
and the similar-title collection handle their own input.

## Comments and authenticated API requests, 2026-12-23

API reads snapshot the current bearer token before worker dispatch, including
during profile restoration. Media downloads never receive account credentials.
The retired v2 comments route returned HTTP 404. Use v3 threaded targets and
reply IDs, preserving the existing escaped HTML handling for comment text.

Only explicit payment confirmation submits the billing POST. Reject concurrent
purchases of the same chapter and never retry a write automatically. Require
the Swift client's success marker before refreshing the account, updating
the corresponding chapter in Details and loading pages in the active reader.

## Alert glass, 2026-12-23

Use the SDK's interactive visual effect view. Keep the presenter live while
the alert fades its own controls and scales the plate. The native effect
setter alone leaves the children visible.

## Alert tracking and feedback, 2026-12-24

The SDK retains the initiating touch and moves the highlight between alert
actions. UISelectionFeedbackGenerator reports a change only when the enabled
target changes. The iOS backend attaches UIKit feedback to the SDL window
and converts local points into window coordinates. SDL rumble approximates
the feedback on other platforms.

## Alert reselection and menu feedback, 2026-12-24

Use the current highlighted action to detect entries. Leaving clears the
target, so reentering the same action emits a new selection event. Menu
presentation prepares selection feedback silently. Dragging into
an enabled row requests selection feedback. Row rebuilds stay silent.

### 2026-12-24 — Alert highlight blending

Keep semantic title colors in the SDK alert text transformer so glass can blend over the live pressed fill. Ordinary button configuration stays unchanged.

### 2026-12-24 — Alert panel tracking and silent menus

The alert glass panel tracks touches forwarded from passive content. Buttons and text fields retain their own tracking. A shared target supplies highlight and selection feedback.

### Navigation rubber-banding — 2026-12-24

Use the top scroll view’s actual overscroll to position the expanded navigation rows. Keep this extra height out of the child safe area and saved collapse position so it cannot change the spring endpoint.

### Scroll position during resize — 2026-12-24

On resize, preserve the leading visible item by index path and the fraction clipped under the adjusted inset. Use content fractions for plain scroll views and when no item can be matched. Reflow retires inertia if the offset needs to move. Keep already collapsed navigation rows collapsed when their combined height changes.

## Text editing · 24 December 2026

Search, alert fields and multiline editors use the shared NXKit text input
model. Automatic presentation chooses inline editing on iOS. The platform
keyboard client exchanges text, traits and selection with NXKit. NXKit owns
the visible layout and hit testing. An explicit overlay keeps the draft on
the system side until the user submits it.

### 2026-12-24 · Text selection and system services

NXKit draws the selection handles after the editor's local clip. Parent
clipping and scrolling still apply. The iOS keyboard responder supplies
UIEditMenuInteraction commands, and UITextLoupeSession samples the visible
content view. The app does not maintain its own list of system services.

### 2026-12-24 · Handle drags during Writing Tools

NXKit owns the selection while the finger is moving. During Writing Tools
it publishes the range to UIKit at the end of the drag. Keyboard traits
are independent of selection updates. Native document edits still pass
through the text delegate.

### 2026-12-24 · Scroll views and text input

Manga details and reader comments opt into interactive keyboard dismissal.
Vertical bounce allows the same gesture on short comment lists. UIKit
drives the iOS keyboard transition, while NXKit owns scrolling and caret
geometry. Other scroll views retain the default dismissal mode of none.
Focus prefers the full editor. Typing reveals the nearest reachable caret
without expanding content insets or the scrollable range.

### 2026-12-24 · Manga details comment touch area

Keep the native XIB's noninteractive placeholder and use text container
insets for the existing padding. The editor spans the rounded container from
the leading edge to the Send button. Measure line height independently of
the previous centering insets so the cell can shrink as well as grow.

## 2026-12-24 — Navigation input during slides

Use UIKit's final destination coordinates for push and pop input. The
temporary departing host stops accepting touches. Both pages remain live
and the existing animation timing and 120 Hz request are unchanged.

## 2026-12-24 — Manga Details background power use

The 10 Hz redraw limit made the fluid background visibly jump between
poses. Let the visible gradient request each scheduled frame again. Its
speed controls the spring motion independently of the display cadence.
Retain the monotonic clock and skip work for detached or hidden hierarchies,
empty bounds and static gradients. The earlier savings on visible Details
were specific to the discarded 10 Hz version.

## 2026-12-24 — Catalog search focus

Keep the activation callbacks, first-responder change and model layout
synchronous. On iOS only, when editing activates search, pace the first
two distinct animation samples together across the navigation bar, search
field and content. This prevents native keyboard activation and initial
keyboard layout from consuming most of the transition. A delayed start
can extend the wall time to completion. The normal clock remains in use
for dismissal and independent animations. Preserve full-resolution content
throughout. A reduced-density grid trial gave inconsistent GPU savings.

## Reader chapter controls · 24 December 2026

Keep chapter navigation in the existing title view. Split the glass pill into three contiguous tap targets. NXKit passes touches through empty space in the side-item container and positions a long menu using its laid-out checked row.

## Reader comments sheet · 24 December 2026

Use the NXKit keyboard layout guide for the comment composer. Keep the 8-point bottom constraint from the Swift XIB and count the keyboard overlap only once in the list and scroll indicator insets. The sheet temporarily extends its frame for editing without changing the selected detent.

## Interactive keyboard dismissal · 24 December 2026

Use the native keyboard guide while the iOS scroll pan changes. Let the system frame notification drive release and cancellation. An interactive comments scroll cannot transfer the same pan to sheet detent dragging while the focused editor has a docked keyboard.

## Reader comments performance · 24 December 2026

Keep the live reader and sheet. Blend the sheet filter at its existing restore and apply dimmer opacity directly to its fill. Keep the Swift reader’s comment fetching and total count. Add rows to the collection in small batches up to two viewports beyond the visible edge. Scrolling and resizing resume preparation as needed.

## Reader comments live glass · 24 December 2026

Use the live canvas as the input to native glass and group filters. Each draw retains its own output clip and blend mode. Reuse matching reductions within that draw and skip key and fill lighting only where both bands are zero. No screen snapshots, changes to sampling density, or refresh caps were introduced.

## Comments sheet GPU sampling · 24 December 2026

Use clamp sampling on the packed native blur atlas. The shader already restricts each tap to the selected tile's texel centers. Bounding the atlas by the tiles actually emitted avoids repeated transparent-border math. Keep the existing capture density, filter taps and full-resolution output. The general-purpose backdrop path still supports transparent samples outside its domain.

## Reader control compositing · 24 December 2026

For pixel-aligned glass controls, pass the preceding blur texture directly to the next reduction shader. Preserve its signed origin, bilinear filtering and transparent exterior. The intermediate target already bounds the output. This avoids drawing a filtered layer and copying it back at each step. Fractional transforms and complex clips keep the existing deferred path. No new snapshots or cross-frame content reuse. Keep hardware antialiasing on iOS. A raster-only diagnostic hurt drag performance.

## Reader page width and comment editing · 24 December 2026

The reader reserves the safe or readable column through flow layout section
insets. Cell sizing and image layout therefore share one width, while gestures
still cover the viewport. A cached image can correct page metadata during cell
setup, so the cell requests relayout on the next main queue turn after attachment.

The comment editor fills the rounded field. Its placeholder passes touches
through and the send button remains above the editor. Text padding stays fixed
as the draft grows. The normal layout pass updates the text and field together
without starting a separate animation for each keystroke.

## Collection list swipe actions · 25 December 2026

The public swipe API follows the iOS 27.1 UIKit headers. Both MvvmFoundation
provider fields feed the shared list configuration. The Swift History
controller in the local iOS ReManga checkout configures only the trailing
destructive “Удалить” action. The port retains that choice. It captures the
model when the action is requested and checks its stable manga ID before
removing the reading and reporting success. This keeps an old index from
deleting a different entry after a reload.

NXKit measures the current action and row, including lateral safe insets.
Text buttons center within the row and stop growing at 80 points. Symbols
use an inline title when vertical space cannot fit a separate caption.
Live resizing remeasures the visible controls. Dragging, release, full
swipe, failed completion, scrolling and reuse share one per-cell gesture.
An invocation token guards against duplicate and late completion.
UIKit reference code is confined to the comparison target. The optional
NXKit scene and isolated History data require `REMANGA_SWIPE_COMPARISON`.

The action strip sits below the moving content and tint. Its clipping
rectangle follows the exposed width on every frame, so even a transparent
cell hides the buttons as soon as the user reverses direction. UIView’s
frame conversion omits layer translations. The cell therefore checks for
an exposed action after normal hit testing establishes eligibility. This
keeps the original label from intercepting a visible action.

Secondary actions grow with their own spring. An armed full swipe follows
the remaining finger travel at reduced speed and completes on release.
Symbol configuration uses medium scale, 13 points beside a title and 18
points for a separate icon. Explicit source symbol metrics still take
precedence. Only the two capture sources need the optional build flag.

### Swipe reversal and frame pacing

When an expanded action disarms, preserve the difference between the
displayed row offset and the current drag. Spring that difference to zero
while tracking the finger. Use drag distance for release decisions so a
quick retreat cannot commit or reopen the still-expanded action. Reuse
one feedback generator for the lifetime of the action strip.

Apply the latest drag sample on the display link, with a high frame rate
request while springs move after lift. Avoid invalidating unchanged
button bounds and label transforms.

The iPhone build uses the Catalog, Details and History Metal catalog in
`app/platforms/ios/Metal`.
It contains source and pipeline descriptions from the physical replay.
The existing NXKit build step generates the GPU archive and libraries.
`REMANGA_METAL_CACHE=AUTO` requires a matching shader ABI and the SDK's
Metal tools. A changed ABI falls back to runtime compilation until a new
capture is available. The simulator still uses the shared SDK catalog.

Each list cell owns its bottom separator. When a swipe strip appears or
is removed, update the row and its predecessor within the section. A
line is transparent while either adjoining row has an action strip.
This keeps configured visibility intact through highlight changes and
avoids neighbor lookups on each animation frame. Reuse resets opacity.

## Reader page strips · 25 December 2026

Some chapters include one-pixel-high images between full pages. Keep
these images in order so saved page indices still identify the same
content. The reader rounds scaled heights to the nearest point with
ties to even, then uses one display pixel if rounding yields zero.
This applies to both initial metadata and corrected image dimensions.
Flow layout continues to require positive item sizes.

## Collection data source changes · 25 December 2026

Use the shared UICollectionView transaction for item, section and diffable
updates. Batch deletes use the old indices and inserts use the final ones.
Commit the final layout and selection together, animate presentation layers
and defer reuse of outgoing or moving views. Reconfiguration passes the
mounted cell back through the provider. A reload requests a replacement.

History keeps the same section and view models for unchanged rows. The
continue action reads the latest saved progress from the surviving model.
A destructive swipe removes the model while the action is active. The
list keeps its underlay and the collection clips the cell from the bottom
at the same rate as the following row moves up. The reader and other
screens do not supply timing, clipping or geometry to the framework.

## Chapters download controls · 25 December 2026

The Chapters menu keeps its view model and visible cell during a snapshot
change. The cell animates the controls over the Swift source's 0.3 seconds
while the collection moves the row. Each collapsible button keeps its
intrinsic size inside a clipped view whose width and opacity follow the
XIB stack's arrangement. Initial binding and reuse apply the state immediately.

NXKit restores the enclosing animation when cancelling a highlight starts a
nested animation. A configured button can interpolate a uniform foreground
during animated layout. The presentation layer recolors the existing text
and template symbol together, avoiding per-frame text layout. Rich content
and independently colored images keep their normal rendering.

## Chapter sort tint · 25 December 2026

The Swift and C++ menu cells both assign the active direction the inherited
tint and the inactive direction the secondary label color. NXKit now stores
the semantic tint as an absent override. This lets ancestor tint changes
and reattachment invalidate cached button images even when controller
roots receive no trait change. The screen needs no dismissal callback or
copy of the profile color.

## Manga Details glass actions · 25 December 2026

The Swift bookmark button opens a menu and manages checkmarks through
the view model. NXKit now reserves automatic arrows for menus that also
manage the button selection. This keeps both bookmark symbols centered
without a screen-specific indicator override.

Bookmark and Play share a glass container with the original 50-point
buttons and 8-point spacing. The container shrinks to the trailing Play
button when there are no bookmark categories. The loading indicator stays
centered on Play. NXKit tracks a glass menu press until release or a hold
and carries its spring into the opening menu. The screen owns no gesture
recognizer or press animation.

## Downloads tab symbol · 25 December 2026

Swift and C++ both supply `square.and.arrow.down` and its filled variant.
NXKit used 25-point regular symbols and limited the full raster height to
28 points. That reduced the taller outline more than the filled symbol.
The shared tab bar now uses UIKit's preferred 18-point medium weight and
large scale, fitting each alignment rectangle independently. The portable
PNG provider approximates large scale at four thirds of the point size
because it has one raster per symbol and no optical metrics.

## Swipe dismissal highlight · 25 December 2026

The collection's dismissal recognizer wins on release, after the cell's
selection recognizer has already highlighted its entire background.
NXKit now lets the layout pan decline selection touches for that cell
while its swipe tint exists. This also covers the return animation.
The dismissal recognizer and action buttons keep their own touch handling.

## History Play button · 25 December 2026

The Swift XIB and C++ cell both use a large filled 50-point capsule with
`play.fill`. NXKit subtracted the large button's horizontal padding before
laying out the image, leaving only 10 points of width. A centered image
can now use symmetric padding in a fixed frame. This preserves directional
spacing, the original tap target and the cell's loading behavior without
requiring History to specify a custom symbol size.

## Reader Like and Bookmark · 25 December 2026

The online reader retains the title view model used by Details or History.
Bookmark groups and selection stay live even when the groups arrive after
presentation. The reader delegates writes to the same selection method as
Details and presents errors on the visible screen. With no groups the menu
button is disabled. The offline reader keeps its toolbar hidden.

ReManga uses the same authenticated chapter vote POST to like and unlike.
One pending vote per shared chapter prevents a second tap from reversing
the first request. The count and filled heart change on success. A late
response updates the original chapter, while the reader observes only
the chapter currently on screen.

The Swift reader sets the done item's tint to system pink at 30% opacity.
NXKit now applies prominent item tint to the toolbar glass with white
content. Plain items retain their foreground tint behavior.

## Reader bookmark menu transition · 25 December 2026

The Swift reader uses a plain button inside a glass toolbar item. NXKit
previously treated this as a free-standing plain button. UIToolbar now
identifies the glass that hosts each control. UIButton uses that surface
when it has no separate menu anchor or glass of its own.

The toolbar uses the shared glass menu transition. A small circular menu
surface grows as the source capsule shrinks, and the two merge inside a
glass container. The moving source uses the radius resolved from its live
bounds. Its raw layer radius was zero, which produced a square flash.
Upward glass menus use the same geometry correction as sheets to keep
the surfaces joined. The bookmark fades with source size and the rows
appear as the capsule contracts. Updating a custom item's tint during
dismissal leaves that capsule attached.

### Profile color picker

ReManga presents the shared NXKit `UIColorPickerViewController`. The Profile delegate previews each continuous selection through Properties and saves the terminal selection so a drag does not repeatedly serialize the library. Existing preset buttons still save immediately.

NXKit uses the same normalized spectrum functions for rendering and hit testing. The color surfaces claim their drag so the surrounding sheet can still dismiss from the header and scroll outside those controls. Swatches, chosen panel and numeric color space are stored in the application's SDL preferences. The eyedropper rasterizes the presenting view when sampling starts. A temporary window overlay draws the sampled image and magnifier, then releases the image on selection, cancellation, resize or dismissal. No native picker is linked to the port.

The renderer uses 8-bit sRGB. P3 editing uses D65 conversion and clips out-of-gamut channels. HDR selection retains the unexposed color and linear multiplier for clients while the display path uses a clipped SDR projection. Profile uses the default maximum exposure of one.

#### Color picker slider interaction

Use the shared NXKit `UISlider` for RGB, opacity and optional exposure. The picker supplies gradient artwork through an internal configuration. The slider owns its ring, lens, thumb pickup, value projection, overdrag and release. A separate spring restores the stretched track while keeping the input bounds and value range fixed. Preserve the active slider's floating-point position during continuous delegate delivery to avoid snapping it to the displayed byte or percentage.

The [UIKit comparison](../ThirdParty/NXKit/Demo/ColorPickerComparison/README.md#slider-assembly) records the ColorPickerUIService assembly and measured presentation geometry. Private Apple selectors are confined to that development fixture. The app and shared library compute the effect without using platform controls.

Use the standard slider's backdrop policy for the transparent color ring. The native color slider has zero sustained displacement below the glass, with independent glass refraction. Animate border width with the optical spring and fade residual blur into the live gradient as the ring settles. Let the plain color-space menu inherit the window tint so Profile's existing live preview updates it. Draw the picker body before the fixed header so both glass buttons sample the segmented control during a stretch.

#### Adaptive picker and keyboard

Keep the mode selector above one shared NXKit `UIStackView`. The color editor and the palette are persistent arranged subviews. Use vertical fill in portrait and equal horizontal sections in landscape when both columns can accommodate a 12-cell row. This also keeps narrow split windows usable. Geometry comes from the presenting view and its safe area. The keyboard only changes the scroll viewport. The picker uses the guide's local overlap once for both content and indicator insets, preserves the pre-edit position, and reveals the active entry after layout.

A full-screen compact sheet leaves corner clipping to the window unless an explicit radius was requested. On iOS the transition coordinator releases its own generation of intermediate geometry on completion. Waiting for one more on-time display callback could otherwise prevent the scheduled renderer from adopting the final window bounds. The display link still drives intermediate layout.

#### Animate the picker axis with the window

Use the same eased progress as the displayed window bounds. The single stack makes room beside the editor while still vertical, then lifts the palette after changing to horizontal. The two positions meet at the midpoint. This path keeps controls apart, avoids a second animation clock and can reverse from the current pose. Saved colors move between their endpoint positions without wrapping into temporary rows. The renderer keeps each timing sample with its geometry so an intervening keyboard layout cannot reset the pose. When a display callback misses its target by less than one interval, iOS can sample the following interval. Older targets and busy buffers are still skipped.

#### Color picker navigation and field contrast

Embed a navigation controller inside the public picker so callers can keep presenting it directly. The child screen registers its scroll view and owns the Colors title and both bar items. Its safe area supplies the resting top inset. Measuring keyboard reveal and restoration relative to that inset lets the shared scroll pocket sample the content beneath the bar. Popover presentation omits Close and disabling sampling removes the eyedropper.

In landscape distinguish the field surfaces from the canvas using the secondary system background. Use the shared sheet adaptation rule for geometry, chrome and interface level. A sheet that fills compact height passes base traits to the controller and its descendants. A card or edge-attached sheet stays elevated. Explicit trait overrides still win. UIKit reports shouldPresentInFullscreen even for the elevated card, so this flag alone cannot determine the level. Preserve the existing portrait surfaces and interpolate colors with the axis transition.

#### Automatic Back history · 26 December 2026

Use the automatic Back item's secondary UIButton menu and existing glass interaction. The owning navigation controller resolves a selected navigation item by identity and calls popToViewController once. Bind each action weakly and reject it after a stack revision. Standalone bars keep their delegate-driven pop behavior. Hidden and replaced Back buttons do not supply a history menu.

Resolve titles from the destination's back bar button item, explicit back button title, then navigation item title. The latter follows UIViewController.title by default. Populate Manga Details' controller title from the same model binding as its custom title view so previous manga screens have names without inspecting view contents.
