#!/bin/sh
# Build the shareable bundle: Linux and Windows binaries plus a copy of the
# game files, in one zip.
#
#   tools/make-bundle.sh            -> dist/hotline-pabianitze.zip
#
# The game files are a copy of the repository's data/. Needs CMake, a C
# compiler with SDL3 for the Linux build, and what tools/build-windows.sh
# needs.
set -eu
cd "$(dirname "$0")/.."

name=hotline-pabianitze
out=dist/$name

tools/build-windows.sh
cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release
cmake --build build-release

rm -rf "$out" "dist/$name.zip"
mkdir -p "$out/data"
cp build-release/$name "$out/"
cp build-win/$name.exe build-win/SDL3.dll "$out/"
cp README.md "$out/"
cp deps/sdl3-mingw/LICENSE.txt "$out/SDL3-LICENSE.txt"

cp -R data/. "$out/data/"

cat > "$out/HOW-TO-RUN.txt" <<'TXT'
Hotline Pabianitze - native port
================================

Windows 10/11:  run hotline-pabianitze.exe

Linux (x86-64): run ./hotline-pabianitze
                Needs SDL3 3.2 or newer from your distribution
                (e.g. `sudo apt install libsdl3-0`, `sudo dnf install SDL3`,
                `sudo pacman -S sdl3`) and glibc 2.34+.

The game files are in data/. Saves go to your user data folder.
Controls and options: README.md.
TXT

(cd dist && cmake -E tar cf $name.zip --format=zip $name)
echo "dist/$name.zip"
