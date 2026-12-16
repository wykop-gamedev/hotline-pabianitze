# Reverse-engineering notes

## The binary
The original `Data/START.EXE` (not in this repository) is a DJGPP COFF executable (gcc 2.7.2, C++, Allegro 3.0)
behind the 2048-byte go32 stub. The game is a 1999 raycaster, "Niszczyciel" by
Tomasz Raniszewski, reworked in 2013 into Hotline Pabianitze.

```sh
tail -c +2049 START.EXE > re/start.coff
```

`re/start.coff` is kept here, so the steps below work without the EXE.

The COFF **still has its symbol table**, so every function and global has its
original name. Use `objdump -t` addresses; `nm` shows them off by 0x10a8.

## Ghidra workflow
From `re/`, after a first `-import start.coff -overwrite`:

```sh
/opt/ghidra/support/analyzeHeadless ghidra hp -process start.coff -noanalysis \
    -scriptPath scripts -postScript ExportGame.java $PWD/decomp
```

`scripts/ExportGame.java` fixes three things that otherwise ruin the
decompile, then writes `decomp/*.c`:
- `.data`/`.bss` are marked volatile. The game busy-waits on IRQ-driven
  globals (`keyb`, `retrace_count`), and without this Ghidra drops the code
  after those loops as unreachable.
- `exit`/`_exit`/`_abort` are marked noreturn.
- cdecl prototypes are applied to libc/Allegro calls; without them call
  arguments go missing.

Other helpers:
- `scripts/ExportSymbols.java` writes `symbols_all.txt`.
- `globals.txt` lists globals with sizes and initial values.
- `scripts/peek.py start.coff d|i|h|b|f|s <hexaddr> [n]` reads typed values
  (constants) from the image.

Ghidra's `ROUND(x)` here is C truncation: gcc sets the x87 control word to
chop before `fistp`, so it maps to a plain `(int)` cast.

x87 comparisons come out as

```c
(byte)(A < B | (byte)(NAN(..) << 10 >> 8) | (byte)((A == B) << 0xe >> 8)) == 1
```

That is `fcom` + `fnstsw` + `and ah, 0x45` + `cmp ah, 1`: only C0 is set, so
it means **strictly** `A < B`, not `A <= B`. `== 0x40` means `A == B`, and a
plain `(... & 0x45) == 0` means `A > B`. Reading the pattern as `<=` made
turning right and walking backwards stick at the start speed. Check the
disassembly (`objdump -d --start-address=...`) when in doubt.

## Functions

| Address | Function | Port |
|---|---|---|
| 0x260c | `main` | `game.c: game_stage()` |
| 0x8d1c | `ray_cast()` | `render.c` |
| 0xe52c | `sort_sprites(int*)` | `render.c` |
| 0xe81c | `draw_sprite(int*, Tsprite*)` | `render.c` |
| 0xee6c | `draw_monster(int*, Tmonster*)` | `render.c` |
| 0xfc5c | `loadmap(char*)` | `loaders.c` |
| 0x105ec | `loadmap2(char*)` | `loaders.c` |
| 0x109bc | `move_fire_ball(Tsprite*)` | `render.c` |
| 0x1251c | `check_bullet_collison_with_monster(Tsprite*)` | `render.c` |
| 0x127ac | `monster_move(Tmonster*)` | `render.c` |
| 0x129ec | `map()` (unused, `map_mode` stays -1) | `render.c` |
| 0x12cfc | `allocate_mem()` | `loaders.c` |
| 0x1399c | `load_gfx_data()` | `loaders.c` |
| 0x14600 | `setmode(short)` | `loaders.c` |
| 0x14640 | `load_pcx(char*, uchar*, short)` | `loaders.c` |
| 0x14820 | `write_pcx` (unused) | — |
| 0x149a0 | `set_pal(uchar[][3], int)` | `loaders.c` |
| 0x14a8c | `build_tables()` | `loaders.c` |
| 0x14d38 | `keyboard_handler()` (INT 9) | `loaders.c` |

## Program structure
- `main()` restarts itself recursively (`main();`) to move to the next
  mission (`etap`). The globals `fifo` (IRQ/Allegro init), `razk` (intro)
  and `sa` (allocation) guard the one-time parts. ESC (`keyb == 1`) returns 0
  all the way up. The port turns this into a loop.
- `etap` is the stage: 0 = mission 1, then 2..7 = missions 2..7 (there's
  no stage 1).
- Story screens use text mode 3 with conio. `cprintf` uses the attribute and
  `\n` is only a line feed; `printf` goes through the BIOS TTY and keeps the
  cell attribute. The intro's "─" padding runs (0xC4) are black on black.
- Input: `keyb` is the last raw XT scancode (releases have bit 7 set), and
  `keystate` holds arrow/Ctrl bits: DOWN 1, UP 2, LEFT 4, RIGHT 8, CTRL 0x10.
- Timing: `retrace_count` is 70 Hz and `clock()` is 91 Hz. The game loop
  itself isn't throttled.

## Data layout
- World units: 128 per cell, angles 0..1920. Trig is
  `cos(6.28 * a / 1920)` (sic, 6.28).
- `world[31][31]` @ 0x5d2a8 is the wall/object layer, indexed `[x][y]`.
  `world1` @ 0x5e1ac is the floor/overlay layer (`LEVELn-P.MAP`).
  Ghidra names some neighbour accesses after unrelated symbols:
  `DAT_5d324` = `world[x+1][y]`, `__polis2` = `world[x-1][y]`,
  `_n_dead` = `world[x][y-1]`, `DAT_5d2ac` = `world[x][y+1]`.
- `Tsprite` (0x1c bytes): x, y, size, dist, image, solid, angle.
- `Tmonster` (0x20 bytes): x, y, step, angle, dist, image, ?, state (byte).
- `fire_ball` @ 0x5fc60 is a global `Tsprite`. Its angle is -1 when idle and
  -2 while exploding.
- `wod[1..5]` @ 0x5f898 runs into `pl`, which therefore acts as `wod[6]`.
- Doubles: `iki` (100.0), `pozx1`/`pozy1` (4.0, the Papanator),
  `copx/copy`, `copx1/copy1` (cops), `pozx/pozy` (Papamobile), `speed1`,
  `spede`.
- Map files: an ASCII header `w h monsters objects`, then a 30x30 grid.
  Negative codes are objects, see `loadmap()` in `src/loaders.c`.
- `PAL.DAT` holds 768 bytes of 6-bit palette. `SHADE.DAT`/`FOG.DAT` are
  256x256 light tables, indexed `[light][colour]`.
- `load_pcx` ignores `bytes_per_line` and overwrites `Palette` with the
  file's 256-colour palette.

## Bugs found
See `docs/DEVIATIONS.md`. The headline one is that every story screen leaves
`keyb == 0x39` behind, which makes Space-triggered screens fire again
straight away.
