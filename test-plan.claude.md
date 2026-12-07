# Plan eksperymentów — Claude

Wersja 0.1, 2026-12-07. Żaden eksperyment nie został jeszcze wykonany. Kryteria to cele inżynierskie, nie wymagania norm. Wszystkie prototypy wyłącznie dla dorosłych.

## 0. Zasady

- Każdy eksperyment ma: ID, hipotezę, układ, procedurę, mierzone wielkości, **kryterium zaliczenia ustalone przed testem** i format logu.
- Log: CSV z Arduino przez Serial, kolumny co najmniej `t_ms,experiment,variant,expected_state,raw_ch1..raw_chN,decoded_state,ambient_lux_note`.
- Wyniki zapisywać w `docs/tests/<ID>.claude.md` (wynik, zdjęcie, wniosek, decyzja).
- **Za recenzją Codexa (`test-plan.codex.md`):** prawda odniesienia niezależna od badanego czujnika (wideo ≥ 60 kl./s albo znacznik położenia na wspólnym zegarze); progi wyznaczane na zbiorze uczącym i **zamrażane** przed walidacją; kryterium rozdzielności klas analogowych: **przerwa ≥ 50 kodów (10 bit) i ≥ 6·max(σ_jest, σ_brak)** — zastępuje moje wcześniejsze „3:1”.
- Wynik „0 błędów na N próbach” oznacza tylko, że przy 95% ufności odsetek błędów < 3/N (reguła trzech). Dla 1000 cykli: < 0,3%.

## 1. Etap 0 — inwentaryzacja (bez zakupów)

| ID | Cel | Zaliczone gdy |
|---|---|---|
| E0.1 | Spis posiadanych części wg `bill-of-materials.claude.md` §1 | Każda pozycja ma status: jest / brak / nie wiem + zdjęcie oznaczeń |
| E0.2 | Sprawdzenie Arduino (model, napięcie logiki 5 V / 3,3 V) i multimetru | Odczyt ADC znanego dzielnika ±2% |

## 2. Etap 1 — pojedyncza kartka (moduł testowy z `mechanics.claude.md` §5)

| ID | Hipoteza | Procedura | Mierzone | Kryterium zaliczenia |
|---|---|---|---|---|
| E1.1 T-IR | Odbiciowy IR odróżnia obecność języka na wysokości 0–10 mm od jego braku | **Surowy** czujnik (TCRT5000 bez modułu albo para IR LED + fototranzystor 940 nm) — moduł z LM393 ma stale zasilany emiter i nie pozwala na pomiar OFF/ON; podkładki 0..12 mm co 2 mm; zapisywać `adc_off` i `adc_on` oraz polaryzację toru; 3 rodzaje zadruku (biały, czarny, ciemny matowy) | sygnał odbicia (dodatnia różnica), nasycenie | Na każdej wysokości 0–10 mm i każdym zadruku, w ciemności, przy świetle biurowym i przy ≥ 1000 lx: rozłączne klasy po zamrożeniu progów, przerwa ≥ 50 kodów i ≥ 6·max(σ); próbki z nasyceniem OFF lub ON odrzucone i raportowane. TCRT5000 sprawdza zasadę, nie zasięg docelowej pary SMD |
| E1.2 T-IR światło | Odporność na światło | Jak E1.1, lampa halogenowa/słońce przez okno, latarka z boku | Nasycenie fototranzystora | Brak nasycenia przy pomiarze OFF albo nasycenie wykrywalne (stan „nieznany”, a nie fałszywy) |
| E1.3 T-amb | Pasywny fototranzystor wykrywa cień języka | Kaseta K2, 5, 50, 300, 1000 lx | Stosunek odsłonięty/zasłonięty | ≥ 3 : 1 przy ≥ 50 lx; zapisać próg, poniżej którego metoda zawodzi |
| E1.4 H | Otwory w 4 tekturach przepuszczają sygnał | Przystawka otworowa Ø 6/8/10, K1 i K2 | Jak E1.1/E1.3 | Jak wyżej; dodatkowo palec na otworze — zapisać zachowanie |
| E1.5 M1 | Para blaszek z językiem daje stabilny styk | Kaseta K3, 300 wsunięć ręcznie; pomiar przy prądzie docelowym (pull-up 47 kΩ, ~0,1 mA) i porównawczo przez 1 kΩ z 5 V (~5 mA); powtórzyć po postoju 48 h | Rezystancja styku, siła wsuwania (waga kuchenna) | **Brak zwarć przy wsuniętym języku i brak przerw po wysunięciu** (korekta za Codexem — wcześniej warunek był odwrócony); R < 10 Ω w 100% zwarć przy prądzie docelowym; siła < 1 N; brak widocznego ścierania |
| E1.6 M4 | Wzorzec mechaniczny (mikroprzełącznik) | Kaseta K4, 300 cykli | Odbicia, czas | Brak błędnych odczytów po debounce 20 ms |
| E1.7 cykle | Trwałość najlepszych 2 wariantów | Serwo-przewracacz, 1000 cykli | Błędy, dryft sygnału | 0 błędów w 1000 cykli; dryft marginesu < 20% |
| E1.9 postój | (za Codexem) Wymuszone ugięcie przez 48 h (języki pod stosem, sprężyny M1) | 30 cykli przed i po postoju | Brak zmiany klasy i marginesu > 20% |
| E1.8 czas | Czas montażu kasety/mechanizmu | Stoper, 5 powtórzeń | s/szt. | Wynik do kosztorysu, bez progu |

**Decyzja po etapie 1:** wybór 2 wariantów do etapu 2. Proponowane kryterium: punkty z macierzy w `recommendations.claude.md`, z wynikami E1.x zamiast szacunków.

## 3. Etap 2 — blok sześciu pozycji

| ID | Hipoteza | Procedura | Kryterium zaliczenia |
|---|---|---|---|
| E2.1 | Wszystkie 6 pozycji rozpoznane | Ręczny blok 5 kartek, każda pozycja 50×, oba kierunki | 300/300 poprawnych po ustabilizowaniu; czas do stabilnego odczytu < 200 ms od położenia kartki |
| E2.2 | Przewracanie kilku kartek naraz i szybkie zmiany | 100 losowych sekwencji; opóźnienie liczone od niezależnie zarejestrowanego położenia (wideo/znacznik) | Zero ustalonych błędnych stron; brak wyniku dłużej niż 200 ms po ustaleniu kartki → LED wygaszona |
| E2.3 | Kartka uniesiona / w połowie obrotu | Kartka trzymana pod kątem 30°, 60°, 90°, 120° | Stan stary albo „nieustalony” (LED wygaszona), nigdy fałszywa trzecia strona |
| E2.4 | Książka trzymana pionowo, do góry nogami, na kolanach | 5 orientacji × 6 pozycji | Jak E2.1 |
| E2.5 | Dłoń / palec nad strefą języków | Dłoń 0–5 cm nad strefą, palec na języku, dłoń nad sąsiednim slotem; emitery po jednym i razem (przesłuch) | **Zero nowych fałszywych pozycji w stanie ustalonym**; jeśli niespełnione — wymagana osłona okienek lub zmiana geometrii (filtr czasowy nie odrzuci stabilnego fałszywego kodu) |
| E2.6 | Wypaczenie kartek | Blok po 24 h w 75–85% RH (łazienka/pojemnik z wilgotną gąbką), potem po wyschnięciu | Jak E2.1 |
| E2.7 | Odczyt przy zmianie zasilania | Zasilacz laboratoryjny / baterie 2,0…3,2 V (2 × AAA) lub 3,0…4,8 V (3 × AAA) | Jak E2.1 w całym zakresie; zapisać napięcie, przy którym spada jasność LED do niewidocznej w dzień |
| E2.8 sieć R | (tylko jeśli wygra wariant stykowy) sieć E24 z `analysis.claude.md` §2.1 | Pomiar kodów ADC w 6 pozycjach, 100× | Klastry rozdzielone, odstęp worst-case ≥ 50 kodów |
| E2.9 cykle | Trwałość finalisty | 5000 zmian strony automatem | 0 błędów; brak rozwarstwienia języków (ocena wizualna) |

## 4. Etap 3 — elektronika, energia, ergonomia

| ID | Cel | Kryterium zaliczenia |
|---|---|---|
| E3.1 | Tablice prawdy i LATCH na Arduino, testy logiki bez sprzętu (testy jednostkowe na PC) | 100% zgodności z tabelą w README §3 + ustalony stan LATCH po wejściu w tryb |
| E3.2 | Prąd w uśpieniu na docelowym MCU | ≤ 5 µA całego układu (cel), ≤ 20 µA (akceptowalne) |
| E3.3 | Prąd średni w użyciu (scenariusz: 30 min/dzień, 50% czasu LED) | Szacowana żywotność ≥ 6 miesięcy na 2 × AAA |
| E3.4 | Jasność LED w świetle dziennym przy końcu baterii | Widoczna z 50 cm przy 500 lx dla napięcia końcowego |
| E3.5 | Ergonomia przycisków z dziećmi — **nie przed oceną ryzyka i bez udostępniania prototypu dzieciom**; zamiast tego pomiar siły i skoku oraz porównanie z dostępnymi na rynku zabawkami | Siła 1,5–3 N (do decyzji), skok wyczuwalny |
| E3.6 | Odwrotna polaryzacja i zwarcie wyjść | Brak uszkodzenia i nagrzewania > 10 K przy włożonych odwrotnie bateriach |

## 5. Etap 4 — przed serią (poza zakresem tej iteracji)

Laboratorium (EN 71-1/-2/-3, EN IEC 62115, EMC), test zrzutu, gryzienia, rozciągania języków i nakładek, test w komorze klimatycznej — wymagania ustalić z laboratorium (`risks.claude.md`).
