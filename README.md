# Hotline Pabianitze — native port

A port of the DOS game *Hotline Pabianitze* (Wykop GameDev / KWEJK Arts
Studio, built on Tomasz Raniszewski's 1999 raycaster "Niszczyciel") to modern
Linux and Windows.

The game code was reverse-engineered from the original `START.EXE` and
translated line by line to C. It runs on SDL3 and reads the **original,
unmodified game data**. Gameplay, levels, graphics and sounds are the
original's; only game-breaking bugs are fixed, and each fix is listed in
[docs/DEVIATIONS.md](docs/DEVIATIONS.md).

## Building

Requirements: CMake ≥ 3.21, a C99 compiler and SDL3 (3.2 or newer). Everything
else is in the repository: the game files in `data/`, stb_vorbis in
`src/thirdparty/`, and the SDL3 files the Windows build needs in `deps/`.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/hotline-pabianitze
```

### Windows

Cross-compiled from Linux into `build-win/`:

```sh
tools/build-windows.sh
```

The script uses `x86_64-w64-mingw32-gcc` if it is installed, otherwise
[`zig cc`](https://ziglang.org/), which ships its own MinGW-w64. The
toolchain file is `cmake/mingw-w64.cmake`. SDL3 comes from
`deps/sdl3-mingw/`, the 64-bit part of the official SDL3 MinGW development
package (3.4.22): `SDL3.dll`, headers, import library and CMake files. If that
folder is missing, the script downloads the package again. The result needs
Windows 10 or later (Universal C Runtime) and was tested under Wine.

### Shareable bundle

```sh
tools/make-bundle.sh    # -> dist/hotline-pabianitze.zip
```

One zip for both systems: the Linux binary, the Windows exe with `SDL3.dll`,
and a copy of the repository's `data/`. The Linux binary uses the system's SDL3
(3.2 or newer) and needs glibc 2.34+. `HOW-TO-RUN.txt` in the zip says so.

### Music

Any `.wav` the game loads can be replaced by an `.ogg` with the same name next
to it, and the `.ogg` is used if present. Stereo files play in stereo.
Decoding uses [stb_vorbis](https://github.com/nothings/stb) (public domain,
`src/thirdparty/`).

## Running

The port reads the game files of the DOS original (its `Data/DANE` folder),
kept in this repository's `data/`. The only change from the original is the
music: `MUZYKA*.ogg` replace the `MUZYKA*.wav` with better versions of the
same tracks. The game expects them next to the executable:

```
hotline-pabianitze(.exe)
data/            <- PCX, WAV/, MAP, PAL.DAT, ...
```

File names are matched case-insensitively. Where it looks, in order:
1. `--data <dir>`
2. `data/` next to the executable, or `../data`, so a build directory inside
   the repository works as is
3. an original install layout next to the executable (`DANE/` or `Data/DANE/`)
4. the same names relative to the current directory

Options:

| Option | Meaning |
|---|---|
| `--data DIR` | location of the game files (default: `data/`) |
| `--fps N` | game loop rate (default 30; the original ran as fast as the CPU allowed) |
| `--scale N` | initial window size (N × 320x240, default 3) |
| `--width W`, `--height H` | initial window size in pixels; one alone gives the other at 4:3. Overrides `--scale` |
| `--fullscreen` | go fullscreen right after start, as Alt+Enter does; Alt+Enter returns to the window size |
| `--mouse-sens F` | mouse turning speed (default 2.0) |
| `--no-widescreen` | keep the original 4:3 view in a wide window |
| `--mission N` | skip the menu and start at mission N (2–7), for testing |

On foot, the 3D view widens with the window, up to 16:9; the life bar moves
to the left corner and the mines counter to the right. Vehicles, the menus
and the story screens stay 4:3 with black bars at the sides.

After the intro comes the original title screen: **1 – Nowa gra**, **2 –
Kontynuuj**. Kontynuuj loads the game saved with F5, and is dimmed when there
is no save. Saves are stored in the user data directory, e.g.
`~/.local/share/Wykop GameDev/Hotline Pabianitze/zapis.sav` or
`%APPDATA%\Wykop GameDev\Hotline Pabianitze\`. Death, a failed mission and the
ending return to this screen.

## Controls

The original keys all work as before. Modern controls come on top:

| Original | Modern | Gamepad | Action |
|---|---|---|---|
| ↑ ↓ | W S | left stick | forward / back |
| ← → | mouse | right stick | turn |
| — | A D | left stick | strafe (on foot); steer in vehicles |
| Ctrl | left mouse button | triggers | fire |
| Space | right mouse button | A, Start | enter/leave vehicle, talk, dismiss screens |
| 1–6 | | d-pad ← ↑ → ↓, X, B | weapons (when collected) |
| W | E | Y | wipers (in the car) |
| F11 | | Back | brightness |
| F5 / F6 | | LB / RB | save / load |
| Ctrl+F11 / Ctrl+F12 | | | slower / faster game (±5 fps) |
| Esc | | | back to the title screen (Esc there quits) |

## Repository layout

| Path | Contents |
|---|---|
| `src/` | the port: `game.c` (main loop, story), `render.c` (raycaster, sprites, HUD), `loaders.c` (maps, PCX, tables), `platform.c` (SDL3 stand-ins for VGA/DOS/Allegro) |
| `re/` | reverse-engineering material: Ghidra scripts, decompiled functions, symbol and global lists, [notes](re/NOTES.md) |
| `docs/DEVIATIONS.md` | every intentional difference from the original |
| `data/` | the game files |
| `deps/sdl3-mingw/` | SDL3 for the Windows build (zlib license, `LICENSE.txt`) |
| `cmake/` | MinGW-w64 toolchain file, `zig cc` wrappers |
| `tools/` | Windows build, bundle, font generator |
