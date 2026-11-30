#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
platform="${1:-macos}"
./scripts/apply-nxkit-patch.sh
cmake -S ThirdParty/NXKit/Submodules/libromfs/generator -B build/host-tools -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/host-tools --target libromfs-generator
host_generator="$PWD/build/host-tools/libromfs-generator"
case "$platform" in
  macos) cmake -S . -B build/macos -G Ninja -DPLATFORM_DESKTOP=ON -DCMAKE_BUILD_TYPE=Release -DLIBROMFS_PREBUILT_GENERATOR="$host_generator";;
  ios) cmake -S . -B build/ios -G Xcode -DPLATFORM_IOS=ON -DLIBROMFS_PREBUILT_GENERATOR="$host_generator";;
  simulator) cmake -S . -B build/simulator -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo -DPLATFORM_IOS=ON -DPLATFORM=SIMULATORARM64 -DLIBROMFS_PREBUILT_GENERATOR="$host_generator";;
  switch) cmake -S . -B build/switch -G Ninja -DPLATFORM_SWITCH=ON -DCMAKE_BUILD_TYPE=Release -DLIBROMFS_PREBUILT_GENERATOR="$host_generator";;
  switch2) cmake -S . -B build/switch2 -G Ninja -DPLATFORM_SWITCH2=ON -DCMAKE_BUILD_TYPE=Release -DLIBROMFS_PREBUILT_GENERATOR="$host_generator" ${NXKIT_SWITCH_SKIA_OUT:+-DNXKIT_SWITCH_SKIA_OUT="$NXKIT_SWITCH_SKIA_OUT"};;
  *) echo "Usage: $0 macos|ios|simulator|switch|switch2" >&2; exit 2;;
esac
if [ "$platform" = switch ] || [ "$platform" = switch2 ]; then
  cmake --build "build/$platform" --target ReManga.nro --parallel 8
elif [ "$platform" = ios ]; then
  cmake --build "build/$platform" --target ReManga --config RelWithDebInfo -- CODE_SIGNING_ALLOWED=NO
elif [ "$platform" = simulator ]; then
  cmake --build build/simulator --target ReManga --parallel 8
else
  cmake --build build/macos --target ReManga --parallel 8
fi
