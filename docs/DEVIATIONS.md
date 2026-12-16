# Różnice względem oryginalnego START.EXE

Port to tłumaczenie zdekompilowanego kodu gry linijka po linijce. Tam, gdzie
celowo zachowuje się inaczej, zmiana jest opisana tutaj. Zmiany, które jedynie
zastępują usługi DOS/Allegro (VGA, przerwanie klawiatury, zegar, dźwięk, FLI)
odpowiednikami z SDL3, nie są wymieniane osobno; zob. `src/platform.c`.

## Poprawki błędów

### Przerywnik odpalający się w kółko (błąd „hitboxa”)
Każdy ekran fabularny kończył się tak:

```c
_keyb = 1;
do {} while (_keyb != 0x39);   /* czekaj na spację */
```

`keyb` to ostatni surowy kod klawisza (scancode), więc po zamknięciu ekranu
nadal miał wartość 0x39 („spacja wciśnięta”). Większość wyzwalaczy fabuły to
`keyb == 0x39 && tak == 2`, czyli spacja przy pojeździe. Już w następnej
klatce ten sam ekran otwierał się więc ponownie. Zamknięcie go wymaga kolejnego
naciśnięcia spacji, a to naciśnięcie znów go wyzwalało. Jedynym wyjściem było
odejście z pola wyzwalacza.

**Poprawka:** `wait_space()` w `src/game.c` czeka na naciśnięcie, potem na
puszczenie klawisza, a na koniec zeruje `keyb`. Zamknięcie ekranu nie liczy
się już jako naciśnięcie spacji w grze. Same wyzwalacze się nie zmieniły, więc
podejście i naciśnięcie spacji działa jak dawniej.

### Ruch uruchamiający pojazdy i ekrany fabularne
`keyb` to po prostu „ostatni scancode”. Każdy warunek w rodzaju `keyb == 0x39`
(spacja) jest spełniony aż do następnego zdarzenia klawiatury, a nie tylko
w klatce naciśnięcia. Co gorsza, podniesienie przedmiotu z kosza udaje
naciśnięcie spacji (`keyb = 0x39`). Przy strzałkach następne zdarzenie
klawiatury zwykle szybko to nadpisywało. Do tego czasu każdy pojazd czy
wyzwalacz, do którego gracz podszedł, działał tak, jakby wciśnięto spację.
Przy WASD i myszy, które nie wysyłają scancode'ów, stan ten utrzymywał się
w nieskończoność: gracz wsiadał do aut, po chwili z nich wysiadał i uruchamiał
ekrany fabularne samym chodzeniem.

**Poprawka:** naciśnięcie klawisza liczy się tylko w jednej klatce gry
(`game_loop()` zeruje `keyb` na końcu klatki, która je widziała). Udawana
spacja z podniesienia przedmiotu nadal działa raz, w następnej klatce, jak
w oryginale. Esc, F5 i F6 zostają na następną klatkę, a puszczenia klawiszy są
zachowywane, bo blokada F11 na nie czeka. Bardzo krótkie stuknięcie, którego
naciśnięcie i puszczenie wypadają między dwiema klatkami, już nie ginie:
platforma wstrzymuje puszczenie o jedną klatkę.

### Dostęp do pamięci poza zakresem
Oryginał w kilku miejscach pisał i czytał poza swoimi buforami, co DOS po
cichu tolerował. Port zamiast tego sprawdza zakresy:
- Nakładki HUD, lina i hak dźwigu (`sam == 4`), panorama miasta i plamy krwi
  potrafią pisać poza 64000-bajtowy bufor klatki. Port używa `put()` w
  `render.c` i pomija piksele spoza zakresu.
- Odczyty sąsiednich pól `world[x±1][y±1]` na krawędzi mapy (`cell()` /
  `wcell()`) czytają sąsiedni wiersz tablicy, gdy mieszczą się w tablicy
  31x31, a poza nią dają 0.
- Każdy bufor obrazu ma 128 KB. Gra wczytuje niektóre pliki PCX do miejsc
  mniejszych niż obraz, np. `desto.pcx` do miejsca na wycieraczki 140x140.
- `monster[]`/`object[]` mają zapas, a `ludzi`/`ludzi1` mają 64 elementy
  (w oryginale 11).

### Niezdefiniowana arytmetyka
- `(int)` z liczb double spoza zakresu (inf po dzieleniu przez zero) używa
  `ftoi()`, które zwraca 0x80000000, tak jak robiła to instrukcja x87 `fistp`.
- 32-bitowe przepełniające się iloczyny w rysowaniu podłogi i w `random()`
  zawijają się jawnie.

### Niewidzialny Papanator (misja 6)
Pozycja Papanatora (`pozx1`/`pozy1`, początkowo pole 4,4) zbliża się do
gracza w każdej klatce każdej misji, nie tylko misji 6, a oryginał ustawiał ją
tylko przy starcie programu. Po przejściu misji 1–5 Papanator zostawał tam,
gdzie skończyła się ta wędrówka. Na mapie misji 6 może to być wnętrze jednego
z dużych zamkniętych pomieszczeń, gdzie nie da się go zobaczyć ani do niego
dojść, a mimo to jego strzały i obrażenia z bliska trafiają gracza przez
ściany.

**Poprawka:** misja 6 zaczyna go na polu 4,4, gdzie stawiał go świeży start
oryginału.

### Strzały wyłączające muzykę
Mikser portu ma 16 głosów i gdy wszystkie były zajęte, używał ponownie
najstarszego, którym zwykle była muzyka. Wystarczająco szybkie strzelanie
z wyrzutni rakiet wyłączało muzykę do końca misji. Teraz najpierw zastępowane
są dźwięki jednorazowe; dźwięk zapętlony (muzyka, silnik) jest zajmowany tylko
wtedy, gdy wszystkie głosy są zapętlone.

### Ekran śmierci
Czekanie oryginału na spację po `blodi.pcx` kończyło się od razu, jeśli
spacja była jeszcze wciśnięta z rozgrywki. Port wymaga nowego naciśnięcia.

## Udogodnienia

### Menu tytułowe, zapis i wczytywanie (zamiast `sejwy.bat`)
Oryginał zapamiętywał postęp tylko jako puste pliki-znaczniki `*.SAV`.
`sejwy.bat` je tworzył, żeby można było przeskoczyć dalej, a `menu.pcx`
(„1 - Nowa gra / 2 - Kontynuuj”) przechodziło wtedy do najdalszej osiągniętej
misji. Port:
- Zawsze pokazuje `menu.pcx` po intrze. **Nowa gra** zaczyna misję 1.
  **Kontynuuj** wczytuje zapisaną grę i jest przyciemnione, gdy zapisu nie ma.
  Spacja/Enter także wybierają Nową grę, a F6 wybiera Kontynuuj.
- **F5 zapisuje, a F6 wczytuje** grę w dowolnym momencie misji. Zapis zawiera
  cały stan gry: każdą zmienną globalną oryginału, lokalną prędkość, skręt
  i jasność z `main()`, stan `random()`, wszystkie sprite'y i potwory oraz to,
  które obrazy PCX są wczytane do których buforów (przy wczytaniu są wczytywane
  ponownie). To plik `zapis.sav` w katalogu zapisów użytkownika
  (`SDL_GetPrefPath`).
- Nadal zapisuje oryginalne pliki-znaczniki po dotarciu do misji, w katalogu
  zapisów. Oryginalna logika kontynuacji jest przetłumaczona, ale menu
  tytułowe zawsze wybiera za nią, więc znaczniki nie są już czytane.
- Po śmierci, przegranej misji i zakończeniu wraca do menu tytułowego zamiast
  wychodzić z programu. Esc w misji też wraca do menu, a Esc w menu wychodzi
  z gry. „Nowa gra” przywraca każdej zmiennej globalnej jej wartość
  początkową.
- `--mission N` zaczyna od razu od misji N przez oryginalną logikę
  kontynuacji, głównie do testów.

### Nowoczesne sterowanie
Strzałki, Ctrl, spacja i pozostałe oryginalne klawisze działają jak dawniej.
Dodatkowo:
- W/S to ruch, A/D ruch w bok, mysz obraca, lewy przycisk myszy strzela,
  a prawy działa jak spacja. Ruch w bok jest nowy; przyspiesza tak jak chód.
  W pojazdach A/D skręcają. Obracanie myszą działa tylko pieszo, bo skręcanie
  pojazdami zależy od prędkości.
- Wycieraczki przeniesiono z W na E, bo W służy teraz do chodzenia naprzód.
- Obsługiwane są pady (SDL3): lewa gałka to ruch i ruch w bok, prawa obrót,
  spusty strzelają, A to spacja, krzyżak oraz X/B wybierają broń, Y włącza
  wycieraczki, Back zmienia jasność, a LB/RB zapisują i wczytują.
- Ctrl+F11 i Ctrl+F12 zmieniają szybkość gry o 5 fps. `menu.pcx` reklamuje
  te klawisze; w oryginale były to klawisze DOSBoxa do zmiany cykli procesora.
- Krótkie komunikaty (zapisano, wczytano, szybkość) pojawiają się u góry
  ekranu.

### Ogg Vorbis i dźwięk stereo
Dźwięk, który gra wczytuje jako `X.wav`, jest czytany z `X.ogg`, jeśli ten
plik istnieje. Dzięki temu nowa muzyka w `data/` zajmuje dwadzieścia razy
mniej miejsca niż w WAV. Pliki stereo zostają teraz stereo; oryginalne efekty
dźwiękowe są mono i to ich nie dotyczy.

Muzyka gra z głośnością 75% (`MUSIC_VOL` w `src/hp.h`); oryginał grał ją na
pełnej głośności, tak samo głośno jak efekty.

### Tempo
Pętla gry w DOS-ie chodziła tak szybko, jak pozwalał (emulowany) procesor,
więc szybkość gry zależała od ustawienia `cycles` w DOSBoxie. Port wykonuje
pętlę w stałym tempie: `--fps`, domyślnie 30. Animacje i ruch są liczone na
klatkę, jak w oryginale, więc wyższe tempo oznacza szybszą grę, tak jak
więcej cykli w DOSBoxie.

### Obraz / sterowanie
- Obraz 320x200 (i tryb tekstowy 720x400) jest powiększany całkowitą
  wielokrotnością i wyświetlany w proporcjach 4:3, jak na monitorze CRT.
  Alt+Enter przełącza pełny ekran.
- **Panoramiczny widok pieszo.** W oknie szerszym niż 4:3 widok 3D dostaje
  więcej kolumn, do 427 (16:9), więc pole widzenia rośnie z 60° do około 80°,
  zamiast rozciągać obraz. Jedna kolumna to jedna jednostka kąta, jak
  w oryginale, więc ściany, podłoga i sprite'y są liczone dokładnie tak jak
  wcześniej, tylko dalej na boki. 320-kolumnowy wzór panoramy miasta powtarza
  się na dodatkowych kolumnach. HUD zachowuje oryginalny układ w środkowych
  320 kolumnach. Pasek życia jest w lewym górnym rogu szerokiego widoku,
  a licznik min w prawym górnym. Czerwony błysk po trafieniu i krwawa kurtyna
  przy śmierci zakrywają cały widok.
  - Sprite'y są teraz rysowane do 59 kolumn poza każdą krawędzią widoku, tak
    jak oryginał robił to dla swojego widoku 4:3 (±219 kolumn od środka).
    W szerokim widoku umierający potwór na krawędzi ekranu jest więc
    animowany, choć oryginał pominąłby go jako niewidocznego.
  - Pojazdy zostają w 4:3 (grafiki kokpitów mają 320 pikseli szerokości)
    z czarnymi pasami po bokach, podobnie menu, ekrany fabularne, ekran
    śmierci i zakończenie. `--no-widescreen` zostawia widok 4:3 także pieszo.
  - W 4:3 klatki są bajt w bajt takie same jak w porcie sprzed tej zmiany
    (sprawdzone zrzutami klatek `HP_SNAP` we wszystkich siedmiu misjach).
- Powtórzenia klawiszy przy ich przytrzymaniu (typematic) są ignorowane.
  W DOS-ie ponownie wysyłały kod naciśnięcia do INT 9; nic w grze od tego nie
  zależy poza opisanym wyżej błędem ponownego wyzwalania.

## Zostawione bez zmian (celowo)
- Ekran sterowania („Sterowanie”) w `main()` nigdy się nie pokazuje.
  `allocate_mem()` ustawia `sa = 1` tuż przed sprawdzeniem, także
  w oryginale. Kod i tak jest przetłumaczony. Gdyby kiedyś się wykonał,
  przyjmie spację oraz klawisz „S”, na który oryginał faktycznie czekał.
- Wszystko, co oryginał gubił (uchwyty sampli, uchwyty plików), jest albo
  zamykane (pliki), albo malutkie (8-bajtowe uchwyty sampli; dane PCM są
  w pamięci podręcznej).
