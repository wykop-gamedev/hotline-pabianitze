# Notatki z reverse engineeringu

## Plik wykonywalny
Oryginalny `Data/START.EXE` (nie ma go w tym repozytorium) to plik
wykonywalny DJGPP COFF (gcc 2.7.2, C++, Allegro 3.0) za 2048-bajtowym
stubem go32. Gra to raycaster „Niszczyciel” Tomasza Raniszewskiego z 1999
roku, przerobiony w 2013 na Hotline Pabianitze.

```sh
tail -c +2049 START.EXE > re/start.coff
```

`re/start.coff` jest trzymany tutaj, więc poniższe kroki działają bez EXE.

COFF **nadal ma tablicę symboli**, więc każda funkcja i zmienna globalna ma
oryginalną nazwę. Używaj adresów z `objdump -t`; `nm` pokazuje je przesunięte
o 0x10a8.

## Praca z Ghidrą
Z katalogu `re/`, po pierwszym `-import start.coff -overwrite`:

```sh
/opt/ghidra/support/analyzeHeadless ghidra hp -process start.coff -noanalysis \
    -scriptPath scripts -postScript ExportGame.java $PWD/decomp
```

`scripts/ExportGame.java` poprawia trzy rzeczy, które inaczej psują
dekompilację, a potem zapisuje `decomp/*.c`:
- `.data`/`.bss` są oznaczone jako volatile. Gra aktywnie czeka na zmienne
  globalne ustawiane przez przerwania (`keyb`, `retrace_count`), a bez tego
  Ghidra uznaje kod za tymi pętlami za nieosiągalny i go pomija.
- `exit`/`_exit`/`_abort` są oznaczone jako noreturn.
- Wywołania libc/Allegro dostają prototypy cdecl; bez nich giną argumenty
  wywołań.

Inne narzędzia:
- `scripts/ExportSymbols.java` zapisuje `symbols_all.txt`.
- `globals.txt` zawiera zmienne globalne z rozmiarami i wartościami
  początkowymi.
- `scripts/peek.py start.coff d|i|h|b|f|s <adres_hex> [n]` czyta z obrazu
  wartości danego typu (stałe).

`ROUND(x)` w Ghidrze oznacza tutaj obcięcie jak w C: gcc ustawia słowo
sterujące x87 na obcinanie przed `fistp`, więc odpowiada to zwykłemu
rzutowaniu `(int)`.

Porównania x87 wychodzą jako

```c
(byte)(A < B | (byte)(NAN(..) << 10 >> 8) | (byte)((A == B) << 0xe >> 8)) == 1
```

To `fcom` + `fnstsw` + `and ah, 0x45` + `cmp ah, 1`: ustawiony jest tylko C0,
więc oznacza to **ostro** `A < B`, a nie `A <= B`. `== 0x40` oznacza
`A == B`, a samo `(... & 0x45) == 0` oznacza `A > B`. Odczytanie tego wzorca
jako `<=` sprawiło, że obrót w prawo i chód do tyłu utykały na prędkości
startowej. W razie wątpliwości sprawdź deasemblację
(`objdump -d --start-address=...`).

## Funkcje

| Adres | Funkcja | W porcie |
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
| 0x129ec | `map()` (nieużywana, `map_mode` zostaje -1) | `render.c` |
| 0x12cfc | `allocate_mem()` | `loaders.c` |
| 0x1399c | `load_gfx_data()` | `loaders.c` |
| 0x14600 | `setmode(short)` | `loaders.c` |
| 0x14640 | `load_pcx(char*, uchar*, short)` | `loaders.c` |
| 0x14820 | `write_pcx` (nieużywana) | — |
| 0x149a0 | `set_pal(uchar[][3], int)` | `loaders.c` |
| 0x14a8c | `build_tables()` | `loaders.c` |
| 0x14d38 | `keyboard_handler()` (INT 9) | `loaders.c` |

## Struktura programu
- `main()` wywołuje sam siebie rekurencyjnie (`main();`), żeby przejść do
  następnej misji (`etap`). Zmienne globalne `fifo` (inicjalizacja
  przerwań/Allegro), `razk` (intro) i `sa` (alokacja) pilnują części
  wykonywanych raz. ESC (`keyb == 1`) zwraca 0 aż do samej góry. Port zamienia
  to na pętlę.
- `etap` to etap gry: 0 = misja 1, dalej 2..7 = misje 2..7 (etapu 1 nie ma).
- Ekrany fabularne używają trybu tekstowego 3 z conio. `cprintf` używa
  atrybutu, a `\n` to tylko przejście do nowej linii; `printf` idzie przez
  BIOS TTY i zachowuje atrybut komórki. Wypełnienia „─” (0xC4) w intro są
  czarne na czarnym.
- Wejście: `keyb` to ostatni surowy scancode XT (puszczenia mają ustawiony
  bit 7), a `keystate` trzyma bity strzałek/Ctrl: DÓŁ 1, GÓRA 2, LEWO 4,
  PRAWO 8, CTRL 0x10.
- Czas: `retrace_count` ma 70 Hz, a `clock()` 91 Hz. Sama pętla gry nie jest
  spowalniana.

## Układ danych
- Jednostki świata: 128 na pole, kąty 0..1920. Trygonometria to
  `cos(6.28 * a / 1920)` (sic, 6.28).
- `world[31][31]` @ 0x5d2a8 to warstwa ścian/obiektów, indeksowana `[x][y]`.
  `world1` @ 0x5e1ac to warstwa podłogi/nakładek (`LEVELn-P.MAP`).
  Ghidra nazywa niektóre odczyty sąsiednich pól od niezwiązanych symboli:
  `DAT_5d324` = `world[x+1][y]`, `__polis2` = `world[x-1][y]`,
  `_n_dead` = `world[x][y-1]`, `DAT_5d2ac` = `world[x][y+1]`.
- `Tsprite` (0x1c bajtów): x, y, size, dist, image, solid, angle.
- `Tmonster` (0x20 bajtów): x, y, step, angle, dist, image, ?, state (bajt).
- `fire_ball` @ 0x5fc60 to globalny `Tsprite`. Jego angle wynosi -1, gdy jest
  bezczynny, i -2 podczas wybuchu.
- `wod[1..5]` @ 0x5f898 przechodzi w `pl`, które działa więc jako `wod[6]`.
- Liczby double: `iki` (100.0), `pozx1`/`pozy1` (4.0, Papanator),
  `copx/copy`, `copx1/copy1` (policjanci), `pozx/pozy` (Papamobile),
  `speed1`, `spede`.
- Pliki map: nagłówek ASCII `szer wys potwory obiekty`, potem siatka 30x30.
  Ujemne kody to obiekty, zob. `loadmap()` w `src/loaders.c`.
- `PAL.DAT` zawiera 768 bajtów 6-bitowej palety. `SHADE.DAT`/`FOG.DAT` to
  tablice oświetlenia 256x256, indeksowane `[światło][kolor]`.
- `load_pcx` ignoruje `bytes_per_line` i nadpisuje `Palette` 256-kolorową
  paletą z pliku.

## Znalezione błędy
Zob. `docs/DEVIATIONS.md`. Najważniejszy: każdy ekran fabularny zostawia
`keyb == 0x39`, przez co ekrany wyzwalane spacją od razu odpalają się
ponownie.
