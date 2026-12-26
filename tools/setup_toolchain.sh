#!/bin/sh
# Download the compiler the build needs into tools_cache/ (gitignored).
#
# armcc comes from the decompme/compilers GitHub releases, the public archive the
# decomp community maintains; nothing here is committed or redistributed by this
# project. The archive holds every 3DS armcc build decomp.me offers; MM3D uses
# 5.04 build 82 (docs/compiler.md), and RVCT 4.1 build 1049 for the SDK and the
# sound library (docs/sdk.md).
#
#   tools/setup_toolchain.sh          # fetch and unpack, skipping what is present
set -eu
REPO=$(cd "$(dirname "$0")/.." && pwd)
CACHE="$REPO/tools_cache"
URL=https://github.com/decompme/compilers/releases/download/compilers/armcc.zip
SHA256=bda0cea5b13a9c3f08322fa76f9f9dcda59bda290f57f1a06e05cd80044fafdb
COMPILER="$CACHE/armcc/5.04/b82/bin/armcc.exe"
SDK_COMPILER="$CACHE/armcc/4.1/b1049/bin/armcc.exe"

if [ -f "$COMPILER" ] && [ -f "$SDK_COMPILER" ]; then
    echo "armcc present: $COMPILER"
    exit 0
fi
mkdir -p "$CACHE/dl"
ZIP="$CACHE/dl/armcc.zip"
if [ ! -f "$ZIP" ]; then
    echo "downloading $URL"
    curl -fsSL -o "$ZIP.part" "$URL"
    mv "$ZIP.part" "$ZIP"
fi
if command -v sha256sum >/dev/null 2>&1; then
    got=$(sha256sum "$ZIP" | cut -d' ' -f1)
else
    got=$(shasum -a 256 "$ZIP" | cut -d' ' -f1)
fi
if [ "$got" != "$SHA256" ]; then
    echo "armcc.zip: sha256 $got, expected $SHA256" >&2
    rm -f "$ZIP"
    exit 1
fi
mkdir -p "$CACHE/armcc"
unzip -q -o "$ZIP" -d "$CACHE/armcc"
echo "armcc unpacked: $COMPILER"
