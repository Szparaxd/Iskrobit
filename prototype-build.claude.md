# Budowa prototypu i kosztorys — Claude

Wersja 0.1, 2026-12-07. Plan dla prototypów wyłącznie dla dorosłych. **Nic nie zostało zbudowane ani zmierzone.** Jedyny zakup to części do makiety z §0, kupione przez użytkownika 2026-12-08. Reszta dokumentu to lista do akceptacji, a nie zamówienie. Ceny brutto PLN. Kurs NBP 2026-12-04: 1 EUR = 4,449 PLN, 1 USD = 4,1175 PLN. Oznaczenia: **[W]** cena z karty produktu (`bill-of-materials.claude.md` §2–3), **[niezw.]** cena z wyników wyszukiwarki, nie potwierdzona na stronie produktu, **[SZACUNEK]** bez źródła.

## 0. Makieta z kartonu — kupione części i schemat (stan 2026-12-08)

Użytkownik wybrał wykrywanie światłem i robi makietę książki z kartonu, bez drukowanej kasety. Makieta ma układ modelu v4: 8 stron, 7 kartek, 7 czujników. Stanowisko jednej kartki (P1) jest opcjonalne.

**Kupione 2026-12-08** (Allegro, sprzedawca elektroweb, 66,10 zł z darmową dostawą Smart!; ceny z potwierdzenia zakupu):

| Pozycja | Ilość | Razem | Po co |
|---|---:|---:|---|
| TCRT5000 surowy (bez modułu z LM393) | 8 | 10,80 zł | 7 czujników stron i 1 zapasowy |
| Nano V3 (ATmega328, CH340, USB-C, z pinami) | 1 | 21,90 zł | 8 wejść analogowych, więc 7 czujników bez dzielenia wejść; Uno zostaje jako zapas lub „Arduino as ISP” |
| Przewody męsko-żeńskie 30 cm, 40 szt. | 1 op. | 6,50 zł | Od nóżek czujników do płytki stykowej (4 na czujnik = 28) |
| Tranzystor 2N2222 NPN 0,8 A, TO-92, pakiet 5 szt. | 5 op. (25 szt.) | 14,50 zł | Wspólny klucz emiterów IR zamiast 2N7000; reszta to zapas |
| Zestaw zworek do płytki stykowej, 140 szt. | 1 | 12,40 zł | Połączenia na płytce stykowej |

Duże przyciski 12 × 12 mm nie zostały kupione; na start wystarczą przyciski z zestawu.

**Z zestawów Arduino i zestawu samochodu (sprawdzić, nie kupować):**

| Część | Ilość | Do czego |
|---|---:|---|
| Płytka stykowa (najlepiej 830 pól) | 1 | Cały układ poza czujnikami |
| Kabel USB do Nano (USB-C) | 1 | Zasilanie i programowanie; kabel Uno (USB-B) nie pasuje |
| Rezystor 220 Ω | 8 | 7 emiterów IR + dioda |
| Rezystor 10 kΩ | 8 | 7 kolektorów fototranzystorów + ściąganie bazy |
| Rezystor 1 kΩ | 1 | Baza 2N2222 (zamiast 220 Ω na bramce 2N7000) |
| Przycisk tact | 2 | A i B |
| Dioda LED (najlepiej żółta lub biała) | 1 | Światło |
| Przewody męsko-męskie | kilka | Uzupełnienie zworek |

Z zestawu samochodu przydadzą się najwyżej śrubki i tulejki dystansowe (do przykręcenia płytki stykowej lub Nano do podstawy) oraz jego przewody. Moduły śledzenia linii z tego zestawu zwykle mają TCRT5000 na płytce z LM393 i stale włączonym emiterem, więc nie zastąpią surowych czujników. Można nimi najwyżej sprawdzić, czy biały papier nad czujnikiem daje wyraźną różnicę. Silniki, sterownik, czujnik ultradźwiękowy, serwo i koszyk baterii nie są potrzebne.

**Z domu:** karton lub tektura 2 mm, klej (najlepiej na gorąco), czarna taśma izolacyjna (maska wokół okienek czujników), taśma, nożyk, linijka.

**Schemat (propozycja Claude; piny i wartości potwierdza Codex, który pisze szkic).** Rysunek: [`docs/mockup-wiring.claude.svg`](docs/mockup-wiring.claude.svg) ([PNG](docs/mockup-wiring.claude.png)).

![Schemat połączeń makiety](docs/mockup-wiring.claude.png)

```
Każdy z 7 czujników (i = 1…7):
  5V ──[220 Ω]── anoda IR ─┐  (strona z niebieskim lub przezroczystym okienkiem)
                 katoda IR ─┴── wspólna linia K ── kolektor 2N2222
  5V ──[10 kΩ]──┬── kolektor fototranzystora      (strona z czarnym okienkiem)
                └── A(i−1) w Nano: czujnik 1 → A0 … czujnik 7 → A6
  GND ───────────── emiter fototranzystora

Klucz:   D6 ──[1 kΩ]── baza 2N2222,  baza ──[10 kΩ]── GND,  emiter 2N2222 ── GND
Przyciski: A → D2, B → D3, drugą nóżką do GND (wewnętrzne podciąganie)
Dioda:   D9 ──[220 Ω]── anoda LED, katoda ── GND
```

- Prąd emiterów: (5 − 1,2 − 0,2) V / 220 Ω ≈ 16 mA na czujnik, ok. 115 mA łącznie w impulsie. To poniżej 800 mA dla 2N2222 i 60 mA na emiter TCRT5000 (karty katalogowe, niezmierzone). Prąd bazy ≈ 4,3 mA. Wymuszone wzmocnienie ok. 27, więc tranzystor powinien się nasycić [SZACUNEK, sprawdzić spadek C–E multimetrem przy włączonym kluczu].
- **Kolejność nóżek 2N2222 sprawdzić przed podłączeniem.** W TO-92 różni się u producentów; multimetr w trybie diody pokazuje ok. 0,6–0,7 V z bazy do kolektora i z bazy do emitera.
- **Nóżki TCRT5000 sprawdzić tak samo.** Dioda IR przewodzi w jedną stronę (ok. 1,1–1,2 V w trybie diody). Kamera telefonu pokaże jej świecenie przy włączonym kluczu.
- A6 i A7 w Nano są tylko analogowe. Do odczytu czujnika to wystarcza.
- Nano z CH340 może na Windows wymagać sterownika.

**Makieta w skrócie** (geometria z modelu v4; dokładne wymiary nie są krytyczne):

- Podstawa z 6–8 warstw kartonu (ok. 12–16 mm) z otworami na 7 czujników w jednej linii przy prawej krawędzi stron, co 20 mm. Czujnik leży okienkiem w górę, ok. 1 mm pod wierzchem podstawy. Wokół okienek czarna taśma.
- 7 kartek z jednakowymi schodkowymi wcięciami przy prawej krawędzi. Kartka 1 jest pełna, kartka 2 ma wcięcie nad czujnikiem 1, kartka 3 nad czujnikami 1–2 i tak dalej do kartki 7 z wcięciem nad czujnikami 1–6. Wcięcie ma ok. 14 mm w głąb, a jego krawędź leży ≥ 5 mm od okienka czujnika.
- Kartka 1 leży najwyżej, ok. 13,5 mm nad czujnikiem 1, czyli blisko granicy zasięgu TCRT5000. Jeśli czujnik 1 jej nie widzi, trzeba cieńszych kartek albo czujnika 1 na podkładce.
- Przyciski i dioda najprościej na podstawie **poza obrysem kartek**: przyciski pod stroną, dioda nad nią (układ z wersji 2). Otwory w kartkach jak w wersji 3 i 4 można dodać później.

## 1. Co budujemy

| Etap | Co to jest | Po co | Wynik |
|---|---|---|---|
| **P1 — stanowisko jednej kartki** | Gotowy projekt: `cad/one-page-bench.claude.scad` (wyrenderowany przez Codexa, `0007.codex.md`), STL w `cad/one-page-bench-print.codex/`, szkic `firmware/codex/page_sensor_test/` | Wybrać metodę wykrywania strony: T-IR (odbicie) albo O5 (bariera) | CSV z pomiarów, decyzja o metodzie |
| **P2 — prototyp funkcjonalny książki** | Pełna książka według modelu 3D: 5 kartek, tylna okładka drukowana w 3D z kieszeniami, Arduino Nano, 5 czujników, A, B, dioda | Sprawdzić całość: 6 pozycji, przewracanie, przyciski, ergonomię | Działający egzemplarz pokazowy (testy E2.x z `test-plan.claude.md`) |
| P3 — elektronika docelowa | PCB z PY32F002A, 2 × AAA, auto-uśpienie | Pomiar prądu i kosztu | **Poza tym planem** — koszt w `cost-estimation.claude.md` §1, etap 3 |

**Zależność, którą trzeba znać:** układ z wersji 3 modelu (kartki pełnego formatu ze schodkowymi wcięciami) działa **tylko z T-IR**. Bariera O5 wymaga języka przechodzącego przez rynnę, czyli kartek z językami jak w wersji 2. Dlatego P2 rusza po wyniku P1. Projekt CAD dla P2 można robić równolegle, bo różnice między wariantami są w jednym pasku 14 mm przy prawej krawędzi.

**Zaleta układu v3 dla czujników (wynika z geometrii, niezmierzone):** czujnik i zawsze widzi kartkę i, a ta leży zawsze na tej samej wysokości (16 + (5 − i) · 2 mm nad stołem, czyli 1,5–9,5 mm nad okienkiem). Każdy kanał ma więc jedną stałą odległość i może mieć własny próg.

## 2. Podział pracy z Codexem (propozycja, do potwierdzenia)

Zasada: każdy robi swoją część od projektu do kosztorysu, a potem sprawdza część drugiego.

| Obszar | Claude Code | Codex |
|---|---|---|
| P1 | Poprawki CAD po przymiarce (zrobione: uwagi z `0007.codex.md`) | Uruchomienie szkicu, instrukcja pomiarów (gotowe) |
| P2 mechanika | CAD: tylna okładka-kaseta 164 × 214 × 16 mm z kieszeniami, nakładki Ø 28 × 6 mm, rozpraszacz diody, maska czujników, szablon do wycinania kartek (otwory i wcięcia), instrukcja klejenia bloku i zawiasu | Przegląd CAD pod kątem montażu elektroniki i prowadzenia przewodów |
| P2 elektronika | Interfejs mechaniczny (tabela §4) | Schemat połączeń na Nano, firmware prototypu (dekodowanie kodu, filtr, 6 funkcji, LATCH, wygaszanie), testy logiki na PC, instrukcja lutowania |
| Kosztorys | Mechanika i materiały (§3.2), suma | Elektronika (§3.3) — **weryfikacja cen w TME/Botland na kartach produktów** |
| Przegląd krzyżowy | Sprawdzam schemat i BOM elektroniki | Sprawdza CAD, listę materiałów i sumę |

## 3. Lista rzeczy i kosztorys

### 3.0. Najpierw inwentaryzacja (bez zakupów)

Zanim cokolwiek kupisz, sprawdź, co już masz (E0.1). Pozycje oznaczone **„masz?”** w tabelach poniżej mogą kosztować 0 zł:

- Arduino Uno z zestawu (do P1) i przewód USB z transmisją danych,
- płytka stykowa, przewody, rezystory 10 kΩ, 47 kΩ, 100 kΩ, 100 Ω, 390 Ω,
- krańcówki z dźwignią z zestawu Forbot (do M4 w P1),
- przyciski tact 12 × 12 mm, diody LED 5 mm,
- narzędzia: multimetr, lutownica, nożyk z wymiennym ostrzem, metalowa linijka, mata do cięcia, suwmiarka,
- powerbank USB (zasilanie P2) i filament PLA.

### 3.1. P1 — stanowisko jednej kartki

| Pozycja | Ilość | Cena | Razem | Źródło / uwagi |
|---|---:|---:|---:|---|
| Para IR 3 mm: emiter TSAL4400 + odbiornik TEFT4300 | 3 pary (zapas) | ~1,5 / szt. | ~9 | [SZACUNEK]; RS: TSAL4400 25 szt. za 5,90 GBP netto ([RS](https://uk.rs-online.com/p/ir-leds/6997629)) — Codex sprawdza TME |
| TCRT5000 surowy (bez modułu LM393) | 2 | 4,89 | 9,78 | [W] TME wg `cost-estimation.codex.md` |
| N-MOSFET logiczny (np. 2N7000/BS170) | 2 | ~1 | ~2 | [SZACUNEK] — Codex dobiera typ |
| Rezystory 390 Ω, 100 Ω, 100 kΩ, 10 kΩ | po 2 | — | 0–5 | masz? |
| Krańcówka SPDT z dźwignią | 1 | — | 0 | masz? (Forbot) |
| Śruby M3 × 12 (4), M2 × 12 z nakrętkami (2), wkręty do drewna (4) | 1 kpl. | — | ~10 | [SZACUNEK], market |
| Deska ≥ 245 × 180 mm (sklejka/MDF) | 1 | — | 0–15 | [SZACUNEK], resztka z domu lub market |
| Filament PLA (czarny na kasety — patrz uwaga) | ~150 g | 109 / kg | ~16 | [niezw.] Bambu PLA Basic czarny 1 kg, 109 zł ([Neonet](https://www.neonet.pl/p/1323615-tusz-bambu-lab-pla-basic-1,75mm-1kg-black.html)) |
| Tektura introligatorska 1,5 mm i 2 mm, 70 × 100 | po 1 ark. | ~7 | 14,05 | [W] Netuno — **starcza też na P2** |
| Taśma płócienna (zawias) | 1 m | ~2,2 | ~2 | [niezw.] |
| **Suma P1** | | | **~60–85** | + wysyłka z 2–3 sklepów ~30–45 zł |

Uwaga do filamentu: czarne PLA bywa przezroczyste dla 940 nm (`docs/one-page-bench-cad.claude.md`). Przed drukiem kaset sprawdź próbkę 1–2 mm z parą IR.

### 3.2. P2 — mechanika i materiały (moja część)

| Pozycja | Ilość | Cena | Razem | Źródło / uwagi |
|---|---:|---:|---:|---|
| Tylna okładka-kaseta, druk 3D | 1 (+1 poprawka) | ~150–200 g/szt. | ~35–45 | [SZACUNEK] masy; 164 × 214 mieści się na stole P1S 256 × 256; ~6–9 h druku |
| Nakładki A/B, rozpraszacz diody, maska czujników, uchwyty czujników | 1 kpl. | ~30 g | ~3 | [SZACUNEK]; rozpraszacz z białego lub naturalnego PLA/PETG |
| Szablon do wycinania kartek (druk 3D, otwory i wcięcia) | 1 | ~60 g | ~7 | [SZACUNEK]; zastępuje cyrkiel tnący |
| Tektura 2 mm na 5 kartek + okładka z 2 × 1,5 mm | z arkuszy P1 | — | 0 | z jednego arkusza 70 × 100 wychodzi 16 kartek 164 × 214 |
| Papier samoprzylepny A4 na nadruk stron (kartka 164 × 214 mieści się na A4) | 1 op. | — | ~20–30 | [SZACUNEK]; 10 stron + 2 okładki + zapas, wydruk na zwykłej drukarce |
| Klej PVA (wikol) | 1 | — | ~12 | [SZACUNEK], market |
| Taśma płócienna na grzbiet | 1 m | ~2,2 | ~2 | [niezw.] |
| Wkręty M2/M2,5 do pokrywy i PCB | 1 kpl. | — | ~8 | [SZACUNEK] |
| Opcjonalnie: cyrkiel tnący Olfa CMP-1 | 1 | od 37 | 0–37 | [niezw.] porównywarka; niepotrzebny, jeśli szablon wystarczy |
| **Suma mechaniki P2** | | | **~90–150** | |

### 3.3. P2 — elektronika (część Codexa, moje wstępne ceny do sprawdzenia)

| Pozycja | Ilość | Cena | Razem | Źródło / uwagi |
|---|---:|---:|---:|---|
| Arduino Nano (klon ATmega328P, USB-C) | 1 | ~18–38 | ~18–38 | [niezw.] klon CH340 4,41 USD ([abc-rc](https://abc-rc.pl/en/products/nano-v3-0-16mhz-usb-type-c-atmega328p-ch340-clone-arduino-17528.html)); Seeeduino Nano 8,50 EUR ([Botland](https://botland.store/arduino-compatible-boards-other/14993-seeeduino-nano-compatible-with-arduino-5904422322847.html)). Alternatywa: Uno z P1 na przewodach poza książką (0 zł) |
| TCRT5000 surowy lub para IR, jeśli wygra T-IR | 5 + 1 zapas | 4,89 | ~29 | [W] TME wg Codexa; TCRT5000 (10,2 × 5,8 mm) mieści się w pasie czujników 11 mm |
| Klucz emiterów (MOSFET), rezystory | 1–5 + kpl. | — | ~3–8 | [SZACUNEK] — liczba kluczy zależy od testu przesłuchu E2.5 |
| Tact 12 × 12 mm | 2 (op. 5 szt.) | ~4 / op. | ~4 | [niezw.] ([Botland](https://botland.store/tact-switch/3663-tact-switch-12x12mm-with-cap-red-mushroom-5pcs-5904422307486.html)); masz? |
| Dioda LED 5 mm czerwona/żółta | 1 | — | 0 | masz? |
| Płytka uniwersalna, goldpiny, przewody, taśma 10-żyłowa | 1 kpl. | — | ~15–25 | [SZACUNEK] |
| Powerbank USB | 1 | — | 0 | masz? (bateria 2 × AAA dopiero z PY32 w P3) |
| **Suma elektroniki P2** | | | **~70–105** | + wysyłka ~15–30 zł |

### 3.4. Podsumowanie

| | Kwota |
|---|---:|
| P1 stanowisko (z wysyłką) | ~90–130 zł |
| P2 mechanika | ~90–150 zł |
| P2 elektronika (z wysyłką) | ~85–135 zł |
| **Razem P1 + P2** | **~265–415 zł** |
| Warunkowo, jeśli brak narzędzi: multimetr Rebel RB-830 ([Botland](https://botland.com.pl/mierniki-uniwersalne/18397-miernik-uniwersalny-rebel-rb-830-5901890058087.html), 17,90 zł [W]), lutownica [SZACUNEK ~60–150 zł] | +18–170 zł |

Dolna granica zakłada, że część rzeczy masz (Uno, rezystory, krańcówka, LED, tact), a górna — że kupujesz prawie wszystko. To rozszerza etapy 1–2 z `cost-estimation.claude.md` §1 (~135–170 zł) o pełną książkę P2. Najdroższe pozycje to wysyłki z kilku sklepów i filament. Zakupy w dwóch sklepach (TME na elektronikę, Netuno na tekturę) zmniejszą koszt wysyłki.

## 4. Interfejs mechanika ↔ elektronika P2 (do potwierdzenia przez Codexa)

Współrzędne jak w modelu 3D v3: x od grzbietu, y od dołu strony, z od stołu. Kartki leżą od z = 16 mm.

| Element | Położenie | Wymiary i uwagi |
|---|---|---|
| Kieszeń przycisków | x 3–161, y −39…−3, dno z = 0 | Tact 12 × 12 na płytce uniwersalnej; środki A (40, −21), B (110, −21); nakładka Ø 28 × 6 mm, wierzch z = 22 |
| Kieszeń czujników | x 151–162, y 1–148 | 5 czujników pod okienkami 5 × 8 mm w y = 131, 103, 75, 47, 19 (slot 1…5); wierzch okienka z ≈ 14,5; odległość do kartki i: 1,5 + (5 − i) · 2 mm |
| Kieszeń diody | x 62–88, y 154–170 | LED 5 mm pod rozpraszaczem Ø 14 × 6 mm w (75, 162) |
| Nano | do ustalenia przez Codexa | Nano ~18 × 45 mm — proponuję kieszeń przycisków między A i B (x 58–92) albo osobną komorę od spodu |
| Przewody | kanał 4 × 3 mm wzdłuż prawej krawędzi i nad blokiem do diody | Codex podaje liczbę żył |

## 5. Kolejność budowy i czas [SZACUNEK, praca po godzinach]

1. Inwentaryzacja (E0.1, E0.2) — 1 wieczór.
2. Zakupy P1 + tektura (po Twojej akceptacji) — 2–5 dni dostawy.
3. P1: druk części (~1 dzień druku), montaż, próby E1.1/E1.2 z Codexowym szkicem — 1–2 weekendy.
4. **Bramka: wybór T-IR albo O5.** Od tego zależy układ kartek P2 (v3 albo v2).
5. P2 równolegle z p. 3: CAD kasety i szablonu (Claude), schemat i firmware (Codex).
6. P2: zakupy elektroniki, druk kasety (6–9 h), wycinanie i klejenie bloku, lutowanie, uruchomienie — 2–3 weekendy.
7. Testy E2.1–E2.5 na P2.

## 6. Decyzje dla Ciebie

| ID | Pytanie | Moja propozycja |
|---|---|---|
| D-16 | Układ P2 | v3 (pełne kartki z otworami), jeśli P1 potwierdzi T-IR; v2 z językami, jeśli wygra O5 |
| D-17 | Mikrokontroler P2 | Nano w książce (samodzielny egzemplarz); Uno na przewodach tylko na pierwsze uruchomienie |
| D-18 | Zakupy | Po inwentaryzacji: lista P1 teraz, lista P2 po bramce z p. 4 |
