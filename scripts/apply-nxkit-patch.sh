#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
patch_file="$PWD/patches/NXKit-source-port.patch"
sdk_dir="$PWD/ThirdParty/NXKit"
# This NXKit revision already includes the source-port patch.
if git -C "$sdk_dir" merge-base --is-ancestor be5081aebc7723356294e6635facaac837c7c100 HEAD 2>/dev/null; then
    exit 0
fi
if [ ! -f "$patch_file" ]; then
    echo "Missing source-port SDK patch: $patch_file" >&2
    exit 1
fi
if git -C "$sdk_dir" apply --reverse --check "$patch_file" 2>/dev/null; then
    exit 0
fi
if ! git -C "$sdk_dir" apply --check "$patch_file"; then
    echo "NXKit patch does not apply cleanly. Preserve local SDK changes and resolve the reported hunks before building." >&2
    exit 1
fi
git -C "$sdk_dir" apply "$patch_file"
