# ReManga-NXKit

A standalone C++20 source port of the original ReManga application using NXKit's **UIKit** component kit. NX-style controls are disabled on every platform.

The native Swift working tree based on `720f8e9` is the reference. The port now follows its `ReManga/` and `Libraries/MvvmFoundation/` hierarchy, controller/view-model/cell names, symbol names, fonts and XIB constants. The old monolithic UI approximation and its WindowedScroll/SearchInput/ListRow widgets have been removed. This is still a fidelity work in progress; it is **not a pixel-perfect release**.

```sh
git submodule update --init --recursive
./scripts/apply-nxkit-patch.sh
./scripts/test.sh
./scripts/build.sh simulator
./scripts/smoke-simulator.sh booted
# Other build targets:
./scripts/build.sh macos
./scripts/build.sh ios
./scripts/build.sh switch
./scripts/build.sh switch2
```

Build one platform at a time; the scripts reuse `build/host-tools` for their native resource generator.

NXKit is an ordinary submodule pinned to `1e613eb3`. `patches/NXKit-source-port.patch` carries the reviewable library changes discovered by this exercise; the build script applies it idempotently. A clean official submodule plus this patch reproduces the source dependency. There is no build-time dependency on a sibling NXKit checkout. Skia's platform archives still need the setup documented by the submodule; unavailable prebuilt archives are prerequisites, not successful builds.

The Apple platform file implements HTTP transport only. Screens and application behavior use the same portable C++ UIKit APIs on iOS, macOS and Switch. On Apple, named system symbols use the native catalog; other platforms use the authored fallback family through an explicit consumer symbol provider. Those fallback glyphs are not SF Symbols or pixel-equivalent artwork.

## Nintendo Switch 2 with kaiHEN

Install [ounce-devkit](https://github.com/ouncebrew/ounce-devkit) into a devkitPro
installation with Switch libcurl and Skia's image and font portlibs. Point
`DEVKITPRO` at that installation. Build the Horizon Graphite/Vulkan Skia
archives with `sh ThirdParty/NXKit/scripts/switch/build_skia.sh` after setting
up the Skia dependencies documented by NXKit. Set `NXKIT_SWITCH_SKIA_OUT`
if the archives were built outside Skia's default `out/horizon-vulkan`.

Run `./scripts/build.sh switch2`. Copy `build/switch2/ReManga.nro` to
`/switch/ReManga/ReManga.nro` on the kaiHEN microSD card and open it from the
homebrew menu. The NRO embeds Inter and the Mozilla HTTPS trust bundle.
The existing `switch` target uses the first-generation console toolchain.

Original `.xib` files are retained beside the translated classes as layout references. Their hierarchy/constraint intent is translated into portable layout code. NXKit's XML nib format is not Apple's XIB format, and this project does not claim an Auto Layout or Apple-nib importer.

See [parity](docs/PARITY.md), [missing-path decisions](docs/DECISIONS.md) and [verification](docs/VERIFICATION.md). Captures use actual native and NXKit simulator builds; a passing smoke test verifies functionality, not pixel parity.
