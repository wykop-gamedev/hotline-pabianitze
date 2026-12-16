#!/bin/sh
# Cross-build the Windows version into build-win/ (exe + SDL3.dll).
#
# Needs CMake and either x86_64-w64-mingw32-gcc or zig. The 64-bit part of the
# official SDL3 MinGW development package is kept in deps/sdl3-mingw; if it is
# missing (or after bumping SDL_VERSION and removing it), it is downloaded.
set -eu
cd "$(dirname "$0")/.."

SDL_VERSION=3.4.22
SDL_DIR=deps/sdl3-mingw
if [ ! -f "$SDL_DIR/x86_64-w64-mingw32/bin/SDL3.dll" ]; then
    mkdir -p deps/dl "$SDL_DIR"
    tarball=deps/dl/SDL3-devel-$SDL_VERSION-mingw.tar.gz
    curl -fL -o "$tarball" \
        "https://github.com/libsdl-org/SDL/releases/download/release-$SDL_VERSION/SDL3-devel-$SDL_VERSION-mingw.tar.gz"
    tar -xzf "$tarball" -C "$SDL_DIR" --strip-components=1
fi

cmake -S . -B build-win -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_TOOLCHAIN_FILE=cmake/mingw-w64.cmake \
    -DSDL3_DIR="$PWD/$SDL_DIR/x86_64-w64-mingw32/lib/cmake/SDL3"
cmake --build build-win
