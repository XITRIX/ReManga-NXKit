# ReManga-NXKit

Standalone C++20 application consuming ThirdParty/NXKit as a pinned Git submodule.
Only link Xitrix::UIKit; UIKIT_BUILD_NXKIT must remain OFF on every platform.
The native Swift reference is ../ReManga (read-only reference, never a build dependency).

Keep screens, data models and behavior portable. Platform code belongs in app/platforms;
currently only the HTTP transport and bundle metadata need platform adaptations.
Implement UIKit-compatible behavior in shared NXKit code and consider every
supported platform. Use native UIKit measurements and reverse engineering in
development and verification only. Shipping code may receive raw window and
display geometry from platform backends. NXKit itself must compute component
layout and behavior. Never instantiate native UIKit controls as runtime layout
probes, and never tune offsets to a screenshot or a specific device.
Use NXKit::new_shared for UIView/UIViewController subclasses. Callbacks retain services
but hold weak view/controller references. All UI and library-state mutations run on
DispatchQueue::main(); background workers perform HTTP and file operations only.

Before claiming parity, compare the same content, device geometry, system appearance,
scroll position and interaction against the native application. A successful build is
not visual verification. Update docs/PARITY.md and docs/DECISIONS.md for each gap or
change. Do not replace missing APIs with inert controls or invent account success.

The port must retain the reference's ReManga directory structure and original basenames,
with .h/.cpp replacing Swift. Preserve view-model/controller/cell responsibilities and
UIKit API use. Fonts, symbols, constraints, spacing, menu actions and navigation items
come from the original source and XIBs. Do not invent replacement app UI. Missing UIKit
paths belong in ThirdParty/NXKit (and the canonical NXKit working tree), with focused
regression coverage, UIKIT_API_PROGRESS.md and a documented minimum implementation.
app/ui now contains capture/smoke scaffolding; screen implementations belong under ReManga.
Apple XIBs copied into ReManga are reference artifacts; NXKit does not load Apple nibs.

Run model tests with scripts/test.sh. Build with scripts/build.sh. SDK-specific and
physical-device results belong in docs/VERIFICATION.md with exact limitations.

After a Switch 2 build is ready, upload the NRO to the configured Switch FTP
server without asking for confirmation. Replace the existing build and remove
ReManga build backups from the Switch. Do not create backup copies on the
console. Prepare or upload `ReManga.shader-bake` only when the user explicitly
requests a shader bake.
