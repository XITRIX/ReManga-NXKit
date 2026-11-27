# Native comparison measurements

16 November 2026; local native ReManga working tree based on `720f8e9`. Its existing user changes were read as reference and left untouched. The native binary was built from that tree into the port's `build/reference` directory.

Device: iPhone 17 Pro simulator, iOS 27, 402x874 logical points, scale 3. Measurements come from the native view hierarchy and screenshots, not guessed placement.

| Native view | Observed geometry |
| --- | --- |
| Catalog | Adjusted top inset 230; columns x=16/145/274, width112, item height200; cover height158. |
| Profile | Expanded bar height106; adjusted insets top168/bottom83, offset y=-168; collection margins top176/left8/bottom91/right8; controller root margins top168/left16/bottom83/right16. |
| Profile grouped rows, settled | Outer x16/width370; backend44; account64; unauthenticated row48; color strip54. |
| Profile initial capture, transient | Content height496; unauthenticated row49.6667; Accounts header y61.6667/h40.3333; second group y250.6667; Appearance header y381.6667; color strip y422. These initial estimates are not settled row-size targets. |
| Profile warm hierarchy | Content height492.6667; unauthenticated rows `(16,166;370,48)` and `(16,313;370,48)`. |
| Color strip | Viewport370x54, content inset left/right16, initial content offset x=-16; 38-point circles with 16-point gaps. |
| Details | Adjusted top116/bottom83; margins top124/left16/bottom91/right16; first stats y494.333; captured cover-holder image height616.333; title/subtitle block width312. |
| Ordinary UIView probe | Default margins8 on every edge; with safe area116/0/83/0, resolved margins124/8/91/8. |

The source port's Profile matches the expanded-title/top-rest state and group insets. Its rounded 493-point content measurement agrees with the settled native 492.6667-point measurement within display rounding; the earlier 496-point capture does not establish a remaining source-layout gap. The settled [native hierarchy](../verification/parity/native/profile-tree.log) and fresh captures are retained under `../verification/parity/native/`. Details initial artwork positioning and text fallback/gradient behavior still need further matched comparisons.
