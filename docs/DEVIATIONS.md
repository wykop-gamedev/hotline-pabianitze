# Deviations from the original START.EXE

The port is a line-by-line translation of the decompiled game code. Where it
behaves differently on purpose, the change is listed here. Changes that only
replace DOS/Allegro services (VGA, keyboard IRQ, timer, sound, FLI) with SDL3
equivalents aren't listed one by one; see `src/platform.c`.

## Bug fixes

### Cutscene re-triggers in a loop (the "hitbox" bug)
Every story screen ended with

```c
_keyb = 1;
do {} while (_keyb != 0x39);   /* wait for Space */
```

`keyb` is the last raw scancode, so after the screen it still read 0x39
("Space down"). Most story triggers are `keyb == 0x39 && tak == 2`: Space
while standing next to a vehicle. The very next frame therefore opened the same
screen again. Dismissing it needs another Space press, and that press
re-triggered it again. The only way out was to step away from the trigger cell.

**Fix:** `wait_space()` in `src/game.c` waits for the press, then for the
release, then clears `keyb`. Dismissing a screen can no longer count as
pressing Space in the game. The triggers themselves are unchanged, so walking
up and pressing Space works as before.

### Movement triggering vehicles and story screens
`keyb` is just "the last scancode". Every check like `keyb == 0x39` (Space)
stays true until some other key event, not only in the frame of the press.
Worse, picking up an item from a bin fakes a Space press (`keyb = 0x39`).
With the arrow keys, the next key event usually overwrote it quickly. Until
then, any vehicle or trigger the player walked up to acted as if Space had
been pressed. With WASD or the mouse, which send no scancodes, it stayed
active indefinitely: the player got into cars, out again after a moment, and
started story screens just by walking.

**Fix:** a key press counts in one game frame only (`game_loop()` clears
`keyb` at the end of a frame that has seen it). The faked Space from an item
pickup still acts once, in the next frame, as in the original. Esc, F5 and F6
are left for the next frame, and releases are kept, since the F11 latch waits
for one. A very short tap whose press and release fall between two frames
is no longer lost: the platform holds the release back by one frame.

### Out-of-bounds memory access
The original wrote and read outside its buffers in several places, which DOS
tolerated silently. The port bounds-checks them instead:
- HUD overlays, the crane cable and hook (`sam == 4`), the skyline and blood
  splats can write past the 64000-byte frame buffer. The port uses `put()` in
  `render.c` and drops the out-of-range pixels.
- Neighbour-cell reads `world[x±1][y±1]` at the map edge (`cell()` /
  `wcell()`) read the adjacent array row when inside the 31x31 array and give
  0 outside it.
- Every image buffer is 128 KB. The game loads some PCX files into slots
  smaller than the image, e.g. `desto.pcx` into the 140x140 wiper slot.
- `monster[]`/`object[]` get headroom, and `ludzi`/`ludzi1` have 64 entries
  (originally 11).

### Undefined arithmetic
- `(int)` of out-of-range doubles (inf after a division by zero) uses
  `ftoi()`, which returns 0x80000000 as the x87 `fistp` did.
- 32-bit overflowing products in the floor caster and in `random()` wrap
  explicitly.

### Invisible Papanator (mission 6)
The Papanator's position (`pozx1`/`pozy1`, starting at cell 4,4) walks
towards the player every frame of every mission, not just mission 6, and the
original only set it at program start. Playing missions 1-5 first left him
wherever that walk ended. On the mission 6 map this can be inside one of the
large sealed-off rooms, where he can't be seen or reached, yet his shots and
contact damage still hit the player through the walls.

**Fix:** mission 6 starts him at cell 4,4, where a fresh start of the
original put him.

### Shots silencing the music
The port's mixer has 16 voices and, when all were busy, reused the oldest,
which was usually the music. Firing the rocket launcher fast enough stopped
the music for the rest of the mission. Now one-shot sounds are reused first;
a looping sound (music, engine) is taken only when every voice loops.

### Death screen
The original's wait for Space after `blodi.pcx` returned at once if Space
was still held from gameplay. The port requires a fresh press.

## Convenience

### Title menu, save and load (replaces `sejwy.bat`)
The original kept progress only as empty `*.SAV` marker files. `sejwy.bat`
created them so you could skip ahead, and `menu.pcx` ("1 - Nowa gra /
2 - Kontynuuj") then jumped to the furthest mission reached. The port:
- Always shows `menu.pcx` after the intro. **Nowa gra** starts mission 1.
  **Kontynuuj** loads the saved game and is dimmed when there isn't one.
  Space/Enter also choose Nowa gra, and F6 chooses Kontynuuj.
- **F5 saves and F6 loads**, at any point in a mission. A save holds the
  whole game state: every global of the original, `main()`'s local speed,
  turn and brightness, the `random()` state, all sprites and monsters, and
  which PCX images are loaded into which buffers (replayed on load). It is
  `zapis.sav` in the user's save directory (`SDL_GetPrefPath`).
- Still writes the original marker files on reaching a mission, into the save
  directory. The original continue logic is translated, but the title menu
  always chooses for it, so the markers are no longer read.
- Returns to the title menu on death, on mission failure and after the ending,
  instead of exiting. Esc in a mission also returns to the menu, and Esc on
  the menu quits. "Nowa gra" resets every global to its start-up value.
- `--mission N` starts directly at mission N through the original continue
  logic, mainly for testing.

### Modern controls
The arrow keys, Ctrl, Space and the other original keys work as before.
On top of them:
- W/S move, A/D strafe, the mouse turns, the left mouse button fires and the
  right mouse button acts as Space. Strafing is new; it accelerates like
  walking. In vehicles A/D steer instead. Mouse turning applies on foot only,
  because vehicle steering depends on speed.
- The wipers moved from W to E, since W now moves forward.
- Gamepads (SDL3) are supported: the left stick moves and strafes, the right
  stick turns, triggers fire, A is Space, the d-pad plus X/B select weapons,
  Y works the wipers, Back sets brightness and LB/RB save and load.
- Ctrl+F11 and Ctrl+F12 change the game speed by 5 fps. `menu.pcx`
  advertises these keys; in the original they were DOSBox's CPU cycle keys.
- Short messages (saved, loaded, speed) appear at the top of the screen.

### Ogg Vorbis and stereo sound
A sound the game loads as `X.wav` is read from `X.ogg` when that file
exists. The shareable bundle uses this to ship the replacement music in a
twentieth of the size. Stereo files now stay stereo; the original sound
effects are mono and unaffected.

The music plays at 75% volume (`MUSIC_VOL` in `src/hp.h`); the original
played it at full volume, as loud as the effects.

### Timing
The DOS game loop ran as fast as the (emulated) CPU allowed, so game speed
depended on DOSBox's `cycles`. The port runs the loop at a fixed rate:
`--fps`, default 30. Animations and movement are per frame, as in the
original, so a higher rate plays faster, as more cycles did in DOSBox.

### Video / input
- The 320x200 picture (and 720x400 text mode) is integer-upscaled and shown
  at 4:3, as on a CRT. Alt+Enter toggles fullscreen.
- **Widescreen on foot.** In a window wider than 4:3, the 3D view gets more
  columns, up to 427 (16:9), so the field of view grows from 60° to about
  80° instead of the picture being stretched. One column is one angle unit,
  as in the original, so the walls, floor and sprites are cast exactly as
  before, just further out to the sides. The skyline's 320-column pattern
  repeats across the extra columns. The HUD keeps its original layout in the
  middle 320 columns. The life bar is in the top left corner of the wide view
  and the mines counter in the top right. The red hurt flash and the dying
  curtain cover the whole view.
  - Sprites are now drawn up to 59 columns past either edge of the view, as
    the original did for its 4:3 view (±219 columns from the centre). In a
    wide view, a dying monster at the edge of the screen therefore animates
    when the original would have skipped it as out of sight.
  - Vehicles stay 4:3 (their cockpit graphics are 320 pixels wide), with
    black bars at the sides, and so do the menus, story screens, death screen
    and ending. `--no-widescreen` keeps the 4:3 view on foot too.
  - At 4:3 the frames are byte-identical to those of the port before this
    change (checked with `HP_SNAP` frame dumps in all seven missions).
- Typematic key repeats are ignored. On DOS they re-sent the make code to
  INT 9; nothing in the game depends on that except the re-trigger bug
  above.

## Kept as-is (on purpose)
- The controls screen ("Sterowanie") in `main()` never shows. `allocate_mem()`
  sets `sa = 1` right before the check, in the original too. The code is
  translated anyway. If it ever runs, it accepts Space as well as the 'S' key
  the original actually waited for.
- Everything the original leaked (sample handles, file handles) is either
  closed (files) or tiny (8-byte sample handles; PCM data is cached).
