#!/usr/bin/env bash

set -euo pipefail

INSTALL_ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
SOURCE_ROOT="$HOME/Downloads/extempore-v0.13.0"

EXT_DIR="$INSTALL_ROOT/extensions/webgpu-textures"
LIB_DIR="$INSTALL_ROOT/lib/extempore/platform-shlibs"
INCLUDE_DIR="$SOURCE_ROOT/build/wgpu-native/include"

clang \
    -std=c11 \
    -Wall \
    -Wextra \
    -O2 \
    -fPIC \
    -dynamiclib \
    -I"$INCLUDE_DIR" \
    -L"$LIB_DIR" \
    -lwgpu_native \
    -Wl,-rpath,@loader_path/../../lib/extempore/platform-shlibs \
    -install_name @rpath/libxtmwebgpu-textures.dylib \
    "$EXT_DIR/xtmwebgpu-textures.c" \
    -o "$EXT_DIR/libxtmwebgpu-textures.dylib"

echo "Build successful."
