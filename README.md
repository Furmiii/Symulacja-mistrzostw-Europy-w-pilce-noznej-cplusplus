# Symulacja Mistrzostw Europy w piłce nożnej

Projekt zaliczeniowy z przedmiotu C++ (IGP 2026).

Program symuluje mistrzostwa Europy w formacie 24 drużyn (faza grupowa i faza pucharowa),
a następnie powtarza turniej wiele razy (domyślnie 10 000), żeby oszacować prawdopodobieństwo, że dana drużyna:

- zajmie 1., 2., 3. lub 4. miejsce w grupie,
- wyjdzie z grupy,
- dojdzie do ćwierćfinału, półfinału i finału,
- zostanie mistrzem Europy.

Parametry drużyn (grupa, nazwa, ranking ELO, zmienność formy, gospodarz) są wczytywane z pliku CSV.

## Autorzy

- Andrzej Romankiewicz ([@andrzej-romankiewicz](https://github.com/andrzej-romankiewicz))
- Bernard Czerniak ([@rumekk](https://github.com/rumekk))
- Łukasz Furmanek ([@Furmiii](https://github.com/Furmiii))

## Wymagania

- kompilator z obsługą C++17 (GCC 8+, Clang 7+ lub Visual Studio 2019+)
- CMake 3.10+ (opcjonalnie, można też skompilować jednym poleceniem `g++`)

## Budowanie

### CMake (Linux, macOS, Windows z MinGW)

```bash
cmake -S . -B build
cmake --build build
```

Program pojawi się w `build/euro_simulation` (w Windows `build\euro_simulation.exe`).

### Windows z Visual Studio

```bash
cmake -S . -B build
cmake --build build --config Release
```

Program pojawi się w `build\Release\euro_simulation.exe`.
Można też otworzyć katalog projektu w Visual Studio (*File → Open → Folder*), które samo wykryje plik `CMakeLists.txt`.

### Bez CMake

```bash
g++ -std=c++17 -O2 -Iinclude src/*.cpp -o euro_simulation
```

## Uruchomienie

Program należy uruchamiać z głównego katalogu repozytorium, bo domyślna ścieżka do danych (`data/euro2024.csv`) jest względna.

```bash
./build/euro_simulation
```

Bez parametrów program wykonuje 10 000 symulacji turnieju dla danych z Euro 2024 i wypisuje tabelę prawdopodobieństw.

### Parametry wiersza poleceń

| Parametr | Opis | Domyślnie |
|---|---|---|
| `-t`, `--teams <plik>` | plik CSV z drużynami | `data/euro2024.csv` |
| `-n`, `--simulations <n>` | liczba symulowanych turniejów (1 – 10 000 000) | `10000` |
| `-s`, `--seed <liczba>` | ziarno generatora liczb losowych; to samo ziarno daje te same wyniki | losowe |
| `--single` | symuluje jeden turniej i wypisuje wszystkie mecze, tabele grup i drabinkę | wyłączone |
| `-o`, `--output <plik>` | zapisuje prawdopodobieństwa do pliku CSV | brak |
| `--host-bonus <elo>` | premia ELO dla gospodarza turnieju | `100` |
| `-h`, `--help` | wyświetla pomoc | |

### Przykłady

```bash
# 100 000 symulacji z ustalonym ziarnem (wynik da się powtórzyć)
./build/euro_simulation -n 100000 -s 2024

# jeden turniej ze wszystkimi wynikami meczów
./build/euro_simulation --single --seed 7

# test na drużynach o równej sile i zapis wyników do pliku
./build/euro_simulation -t data/rowne_druzyny.csv -o wyniki.csv

# symulacja bez przewagi gospodarza
./build/euro_simulation --host-bonus 0
```

### Przykładowy wynik

Fragment wyniku dla `-n 100000 -s 2024` (pełny wynik zawiera wszystkie 24 drużyny i tabelę szans zajęcia każdego miejsca w grupie):

```
Drużyna        Gr.   ELO Wyjście z gr.  Ćwierćfinał     Półfinał        Finał  Mistrzostwo
Francja         D   2085         97.5%        83.4%        61.3%        42.1%        28.6%
Anglia          C   2030         97.9%        76.7%        48.5%        25.9%        14.2%
Hiszpania       B   2020         95.0%        70.8%        42.3%        23.1%        11.8%
Niemcy          A   1920         97.0%        65.9%        40.2%        21.9%        11.1%
Portugalia      F   2015         98.9%        62.5%        38.0%        21.2%        10.3%
Belgia          E   1990         98.2%        64.4%        29.5%        15.0%         6.8%
Holandia        D   1980         86.8%        61.3%        31.8%        15.7%         6.3%
...
```

Dla porównania: Euro 2024 wygrała Hiszpania, pokonując w finale Anglię. Niemcy mają w symulacji wyższe szanse,
niż wynikałoby z samego rankingu, bo jako gospodarz dostają premię +100 ELO w każdym meczu.

Z opcją `--single` program wypisuje przebieg jednego turnieju: wszystkie mecze grupowe, tabele grup,
ranking drużyn z trzecich miejsc oraz kolejne rundy fazy pucharowej z informacją o dogrywce i rzutach karnych.

## Plik wejściowy

Plik CSV z separatorem `,` i kodowaniem UTF-8. Pierwszy wiersz to nagłówek. Puste wiersze i wiersze zaczynające się od `#` są pomijane.

```csv
grupa,nazwa,elo,zmiennosc_formy,gospodarz
A,Niemcy,1920,50,1
A,Szkocja,1760,50,0
```

| Kolumna | Znaczenie |
|---|---|
| `grupa` | litera grupy od `A` do `F` |
| `nazwa` | nazwa drużyny (musi być unikalna) |
| `elo` | ranking ELO drużyny (liczba dodatnia) |
| `zmiennosc_formy` | odchylenie standardowe losowej formy w jednym meczu, w punktach ELO (0 = drużyna zawsze gra na swoim poziomie) |
| `gospodarz` | `1` jeśli drużyna jest gospodarzem turnieju, w przeciwnym razie `0` |

Program sprawdza, czy plik zawiera dokładnie 24 drużyny, po 4 w każdej z grup A–F. Przy błędzie wypisuje numer wiersza i opis problemu.

### Dołączone dane

- `data/euro2024.csv` – 24 drużyny z Euro 2024 w rzeczywistych grupach. Rankingi ELO to przybliżone, zaokrąglone wartości z [World Football Elo Ratings](https://www.eloratings.net/) z początku 2024 roku. Zmienność formy oszacowaliśmy sami: mniejszą dla drużyn regularnie grających na wysokim poziomie, większą dla drużyn mniej przewidywalnych. Niemcy są gospodarzem.
- `data/rowne_druzyny.csv` – 24 drużyny o identycznej sile, bez losowej formy. Służy do sprawdzenia poprawności symulacji: każda drużyna powinna mieć ok. 4,2% szans na tytuł (1/24) i ok. 66,7% szans na wyjście z grupy (16/24).

## Model symulacji

### Siła drużyny w meczu

Przed każdym meczem wyznaczamy siłę drużyny w tym konkretnym spotkaniu:

```
ELO_meczowe = ELO + premia_gospodarza + forma,    forma ~ N(0, zmiennosc_formy)
```

Oczekiwany wynik drużyny (wzór ELO):

```
E = 1 / (1 + 10^((ELO_rywala - ELO) / 400))
```

### Gole

Mecz dzielimy na 6 przedziałów po 15 minut. W każdym przedziale drużyna strzela gola z prawdopodobieństwem:

```
p = 2 * 0.20 * E
```

Dla drużyn o równej sile `p = 0.20`, co daje średnio 1,2 gola na drużynę i ok. 2,4 gola na mecz.
Suma prawdopodobieństw obu drużyn jest stała, więc różnica sił nie zmienia średniej liczby goli w meczu,
tylko to, która drużyna strzela częściej. Wynik 0:0 zdarza się w ok. 7% meczów równych drużyn.

### Faza grupowa

- każda drużyna gra z każdą w swojej grupie (6 meczów w grupie),
- za zwycięstwo 3 punkty, za remis 1 punkt,
- kolejność w tabeli: punkty, różnica bramek, bramki zdobyte, liczba zwycięstw, a na końcu losowanie.

### Faza pucharowa

- awansują dwie najlepsze drużyny z każdej grupy i 4 najlepsze drużyny z trzecich miejsc (ranking 3. miejsc według tych samych kryteriów),
- drabinka 1/8 finału odpowiada schematowi Euro 2024 (np. 1A – 2C, 1B – 3A/D/E/F, 2A – 2B),
- przy remisie po 90 minutach jest dogrywka (2 przedziały po 15 minut), a jeśli nadal jest remis – rzuty karne: seria 5 rzutów, potem „nagła śmierć”; każdy rzut jest wykorzystany z prawdopodobieństwem 75%.


## Struktura projektu

```
├── CMakeLists.txt
├── data/
│   ├── euro2024.csv              dane drużyn Euro 2024
│   └── rowne_druzyny.csv         drużyny o równej sile (test)
├── include/
│   ├── Team.h                    struktura drużyny
│   ├── MatchResult.h             struktura wyniku meczu
│   ├── TournamentFormat.h        stałe opisujące format turnieju
│   ├── SimulationSettings.h      parametry modelu
│   ├── TeamLoader.h              wczytywanie i walidacja pliku CSV
│   ├── MatchSimulator.h          symulacja pojedynczego meczu
│   ├── GroupStage.h              faza grupowa i tabele
│   ├── KnockoutStage.h           drabinka i faza pucharowa
│   ├── Tournament.h              przebieg całego turnieju
│   ├── TournamentStatistics.h    zliczanie wyników wielu symulacji
│   ├── ReportPrinter.h           wypisywanie wyników i zapis CSV
│   └── CommandLineOptions.h      parametry wiersza poleceń
└── src/
    └── *.cpp                     implementacje powyższych modułów i main.cpp
```

## Konwencja nazewnictwa

- typy (`struct`, `class`): **PascalCase**, np. `MatchResult`, `TournamentStatistics`
- funkcje, zmienne i pola: **camelCase**, np. `playGroupMatch`, `homeGoals`
- stałe: **UPPER_SNAKE_CASE**, np. `TEAMS_PER_GROUP`
- zmienne logiczne zaczynają się od `is`, `was` lub `has`, np. `isHost`, `wasExtraTimePlayed`
- nazwy plików odpowiadają głównemu typowi lub modułowi, np. `MatchSimulator.h` / `MatchSimulator.cpp`
- nazwy są opisowe, bez skrótów
