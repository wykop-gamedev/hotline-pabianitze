# Hotline Pabianitze — natywny port

Port DOS-owej gry *Hotline Pabianitze* (Wykop GameDev / KWEJK Arts Studio,
zbudowanej na raycasterze „Niszczyciel” Tomasza Raniszewskiego z 1999 roku)
na współczesnego Linuksa i Windowsa.

Kod gry został odtworzony (reverse engineering) z oryginalnego `START.EXE`
i przetłumaczony linijka po linijce na C. Działa na SDL3 i czyta
**oryginalne, niezmienione pliki gry**. Rozgrywka, poziomy, grafika i dźwięki
pochodzą z oryginału; poprawione są tylko błędy psujące grę, a każda poprawka
jest opisana w [docs/DEVIATIONS.md](docs/DEVIATIONS.md).

## Budowanie

Wymagania: CMake ≥ 3.21, kompilator C99 i SDL3 (3.2 lub nowsze). Cała reszta
jest w repozytorium: pliki gry w `data/`, stb_vorbis w `src/thirdparty/`,
a pliki SDL3 potrzebne do wersji na Windowsa w `deps/`.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/hotline-pabianitze
```

### Windows

Kompilacja skrośna z Linuksa do `build-win/`:

```sh
tools/build-windows.sh
```

Skrypt używa `x86_64-w64-mingw32-gcc`, jeśli jest zainstalowany, a w przeciwnym
razie [`zig cc`](https://ziglang.org/), który ma własny MinGW-w64. Plik
toolchaina to `cmake/mingw-w64.cmake`. SDL3 pochodzi z `deps/sdl3-mingw/`,
czyli 64-bitowej części oficjalnej paczki deweloperskiej SDL3 dla MinGW
(3.4.22): `SDL3.dll`, nagłówki, biblioteka importu i pliki CMake. Jeśli tego
katalogu brakuje, skrypt pobierze paczkę ponownie. Wynik wymaga Windowsa 10
lub nowszego (Universal C Runtime) i był testowany pod Wine.

### Paczka do udostępniania

```sh
tools/make-bundle.sh    # -> dist/hotline-pabianitze.zip
```

Jeden zip dla obu systemów: plik wykonywalny dla Linuksa, exe dla Windowsa
z `SDL3.dll` i kopia katalogu `data/` z repozytorium. Wersja linuksowa używa
systemowego SDL3 (3.2 lub nowszego) i wymaga glibc 2.34+. Mówi o tym plik
`HOW-TO-RUN.txt` w zipie.

### Muzyka

Każdy plik `.wav`, który wczytuje gra, można zastąpić plikiem `.ogg` o tej
samej nazwie obok niego; jeśli `.ogg` istnieje, zostanie użyty. Pliki stereo
grają w stereo. Dekodowanie: [stb_vorbis](https://github.com/nothings/stb)
(domena publiczna, `src/thirdparty/`).

## Uruchamianie

Port czyta pliki gry z oryginału na DOS (jego katalog `Data/DANE`), trzymane
w katalogu `data/` tego repozytorium. Jedyna zmiana względem oryginału to
muzyka: `MUZYKA*.ogg` zastępują `MUZYKA*.wav` lepszymi wersjami tych samych
utworów. Gra szuka ich obok pliku wykonywalnego:

```
hotline-pabianitze(.exe)
data/            <- PCX, WAV/, MAP, PAL.DAT, ...
```

Wielkość liter w nazwach plików nie ma znaczenia. Kolejność szukania:
1. `--data <katalog>`
2. `data/` obok pliku wykonywalnego albo `../data`, więc katalog budowania
   wewnątrz repozytorium działa od razu
3. układ oryginalnej instalacji obok pliku wykonywalnego (`DANE/` lub
   `Data/DANE/`)
4. te same nazwy względem bieżącego katalogu

Opcje:

| Opcja | Znaczenie |
|---|---|
| `--data KATALOG` | położenie plików gry (domyślnie `data/`) |
| `--fps N` | tempo pętli gry (domyślnie 30; oryginał chodził tak szybko, jak pozwalał procesor) |
| `--scale N` | początkowy rozmiar okna (N × 320x240, domyślnie 3) |
| `--width SZER`, `--height WYS` | początkowy rozmiar okna w pikselach; podanie tylko jednego wylicza drugi w proporcji 4:3. Ma pierwszeństwo przed `--scale` |
| `--fullscreen` | pełny ekran zaraz po starcie, tak jak Alt+Enter; Alt+Enter wraca do okna w podanym rozmiarze |
| `--mouse-sens F` | czułość obracania myszą (domyślnie 2.0) |
| `--no-widescreen` | oryginalny widok 4:3 także w szerokim oknie |
| `--mission N` | pomija menu i zaczyna od misji N (2–7), do testów |

Pieszo widok 3D poszerza się razem z oknem, maksymalnie do 16:9; pasek życia
przesuwa się wtedy do lewego rogu, a licznik min do prawego. Pojazdy, menu
i ekrany fabularne zostają w 4:3 z czarnymi pasami po bokach.

Po intrze pojawia się oryginalny ekran tytułowy: **1 – Nowa gra**,
**2 – Kontynuuj**. Kontynuuj wczytuje grę zapisaną klawiszem F5 i jest
przyciemnione, gdy zapisu nie ma. Zapis trafia do katalogu danych
użytkownika, np. `~/.local/share/Wykop GameDev/Hotline Pabianitze/zapis.sav`
albo `%APPDATA%\Wykop GameDev\Hotline Pabianitze\`. Śmierć, przegrana misja
i zakończenie wracają do tego ekranu.

## Sterowanie

Wszystkie oryginalne klawisze działają jak dawniej. Nowoczesne sterowanie
działa dodatkowo:

| Oryginał | Nowoczesne | Pad | Akcja |
|---|---|---|---|
| ↑ ↓ | W S | lewa gałka | naprzód / do tyłu |
| ← → | mysz | prawa gałka | obrót |
| — | A D | lewa gałka | ruch w bok (pieszo); skręt w pojazdach |
| Ctrl | lewy przycisk myszy | spusty | strzał |
| Spacja | prawy przycisk myszy | A, Start | wsiadanie/wysiadanie, rozmowa, zamykanie ekranów |
| 1–6 | | krzyżak ← ↑ → ↓, X, B | bronie (gdy zebrane) |
| W | E | Y | wycieraczki (w samochodzie) |
| F11 | | Back | jasność |
| F5 / F6 | | LB / RB | zapis / wczytanie |
| Ctrl+F11 / Ctrl+F12 | | | wolniejsza / szybsza gra (±5 fps) |
| Esc | | | powrót do ekranu tytułowego (tam Esc wychodzi z gry) |

## Układ repozytorium

| Ścieżka | Zawartość |
|---|---|
| `src/` | port: `game.c` (główna pętla, fabuła), `render.c` (raycaster, sprite'y, HUD), `loaders.c` (mapy, PCX, tablice), `platform.c` (zamienniki VGA/DOS/Allegro na SDL3) |
| `re/` | materiały z reverse engineeringu: skrypty Ghidry, zdekompilowane funkcje, listy symboli i zmiennych globalnych, [notatki](re/NOTES.md) |
| `docs/DEVIATIONS.md` | wszystkie celowe różnice względem oryginału |
| `data/` | pliki gry |
| `deps/sdl3-mingw/` | SDL3 do wersji na Windowsa (licencja zlib, `LICENSE.txt`) |
| `cmake/` | plik toolchaina MinGW-w64, nakładki na `zig cc` |
| `tools/` | budowanie dla Windowsa, paczka, generator czcionki |
