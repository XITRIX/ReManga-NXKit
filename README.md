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

### Bake the shared Switch 2 shader cache

Build and launch `NXKitShaderBaker.nro` from the homebrew menu. The baker runs
NXKit rendering cases offscreen and exits after exporting the cache. It needs
no ReManga data or request file.

```sh
cmake -S . -B build/switch2 -DNXKIT_SWITCH_ADDRESS="$SWITCH_ADDRESS" -DNXKIT_SWITCH_SD_ROOT=
cmake --build build/switch2 --target NXKitShaderBaker.nro
# Copy build/switch2/NXKitShaderBaker.nro to /switch/ and launch it.
cmake --build build/switch2 --target NXKit.switch-shader-import
cmake --build build/switch2 --target ReManga.nro
```

For a mounted card, set `NXKIT_SWITCH_SD_ROOT` and clear
`NXKIT_SWITCH_ADDRESS`. FTP defaults to port 5000 and supports credentials
through `NXKIT_SWITCH_FTP_USER` and `NXKIT_SWITCH_FTP_PASSWORD`.
Set `NXKIT_SWITCH_SHADER_SEED_ROOT` in another app to use the same local
cache bundles. A matching renderer fingerprint selects the bundle automatically.

To measure ReManga coverage on demand, build `ReManga.switch-shaders`.
It embeds the imported cache and stages files in `build/switch2/shader-verify/`.
Launch the staged ReManga NRO with its one-shot request in `/switch/`.
Then build `ReManga.switch-shader-verify` to retrieve the replay log and
publish the key count and runtime misses in `build/switch2/switch-package/`.

Original `.xib` files are retained beside the translated classes as layout references. Their hierarchy/constraint intent is translated into portable layout code. NXKit's XML nib format is not Apple's XIB format, and this project does not claim an Auto Layout or Apple-nib importer.

See [parity](docs/PARITY.md), [missing-path decisions](docs/DECISIONS.md) and [verification](docs/VERIFICATION.md). Captures use actual native and NXKit simulator builds; a passing smoke test verifies functionality, not pixel parity.
