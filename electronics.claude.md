# Elektronika — Claude

Wersja 0.1, 2026-12-07. Znaczniki: patrz `analysis.claude.md`. Schematy są blokowe/funkcjonalne — nie zostały zbudowane ani zasymulowane w SPICE. Ceny: `bill-of-materials.claude.md` §3.

## 1. Wymagania funkcjonalne

| ID | Wymaganie | Źródło |
|---|---|---|
| F1 | Wejścia: A, B (przyciski), 5 kanałów detekcji strony | README §2, `page-detection.claude.md` |
| F2 | Wyjście: 1 LED, widoczna w dzień | README §2 |
| F3 | Funkcje: WIRE, NOT, AND, OR, XOR, LATCH wg pozycji 1–6 | README §3 |
| F4 | Czas reakcji na przycisk < 50 ms, na zmianę strony < 200 ms od ustalenia kartki | README §14, E2.1 |
| F5 | Uśpienie z wybudzeniem przyciskiem; prąd uśpienia ≤ 5 µA (cel) | `architecture.claude.md` §3 |
| F6 | Ochrona przed odwrotnym włożeniem baterii | README §8 |
| F7 | Pola programowania i testu na PCB | README §8C |

## 2. Porównanie architektur

| Kryterium | A. Bramki 74HC (bez MCU) | B. Arduino (stanowisko) | C. Tani MCU na własnej PCB |
|---|---|---|---|
| Zasada | 3 × 74HC00 + selekcja (74HC148 + 74HC151 + logika SPST) + osobny latch | Płytka UNO + płytka stykowa | Jeden MCU, tablice prawdy w firmware |
| Liczba układów scalonych | 5–7 **[SZACUNEK]** | — | 1 |
| Liczba elementów (bez czujników) | ~25–35 | — | ~10–14 |
| Koszt części logiki w serii (1000 szt.) | ~5–9 PLN **[SZACUNEK z README §10 + selekcja]** | nie dotyczy | ~0,5–4 PLN (PY32F002A … ATtiny404, §3) |
| Detekcja optyczna | wymaga komparatorów (LM339) i stałych progów → brak adaptacji | pełna | pełna, z kalibracją w firmware |
| Uśpienie | statyczny pobór CMOS bardzo mały, ale fotoczujniki/dzielniki ciągle zasilane | nie dotyczy | µA, czujniki wyłączane |
| Elastyczność (zmiana lekcji) | nowa PCB | pełna | aktualizacja firmware |
| Wartość edukacyjna | „prawdziwe bramki”, ale dziecko ich nie widzi | — | taka sama dla dziecka |
| Rola | **odrzucić dla produktu** (ewentualnie zestaw dla starszych) | **teraz: przyrząd pomiarowy** | **docelowa** |

Wniosek: **C** w produkcie, **B** do eksperymentów. Wariant A jest droższy, trudniejszy w montażu i nie radzi sobie z optyką bez dodatkowych układów. **[DECYZJA proponowana D-12]**

## 3. Wybór MCU

Dane z kart katalogowych i LCSC/TME, sprawdzone 2026-12-07 (źródła: `bill-of-materials.claude.md` §3.1). Prądy uśpienia to wartości **typowe** z kart, nie maksymalne.

| MCU | Obudowa / I/O | Zasilanie | Uśpienie z wybudzeniem pinem (typ.) | ADC | Programowanie | Cena 50–100 szt. | Cena ~1000 szt. | Cena ~5000 szt. |
|---|---|---|---|---|---|---:|---:|---:|
| **Puya PY32F002AF15P6** | TSSOP20 / 18 | **1,7–5,5 V** | Stop 4,5–6 µA | 12-bit, 9 kan. zewn. | SWD | 0,1675 USD | 0,1167 USD (490+) | 0,0986 USD (4970+) |
| WCH CH32V003F4P6 | TSSOP20 / 18 | **2,7–5,5 V** | Standby 7,6–9,1 µA | 10-bit, 8 kan. | 1-wire SDI (SWIO) | 0,2388 USD | 0,1733 USD (500+) | 0,1473 USD (4000+) |
| Microchip ATtiny404 | SOIC14 / 12 | 1,8–5,5 V | ~0,1 µA (power-down, ATtiny402 DS) | 10-bit, 10 kan. | UPDI | 1,0189 USD (100+) | 0,9081 USD | — |
| Microchip ATtiny402 | SOIC8 / 6 (5 + UPDI) | 1,8–5,5 V | 0,1 µA | 10-bit, 6 kan. | UPDI | 1,0751 USD (100+) | 0,9726 USD | — |
| Padauk PFS154 | SOP8/14/16 | 2–5,5 V | niesprawdzone | **brak ADC** | własny programator | 0,0943 USD (5+) | — | 0,0454 USD |

Wnioski:

1. **CH32V003 nie nadaje się do 2 × AAA** — minimalne 2,7 V to 1,35 V na ogniwo, czyli wyłączenie przy dużej części niewykorzystanej pojemności baterii alkalicznej **[FAKT co do 2,7 V; SZACUNEK co do utraconej pojemności]**. Do rozważenia tylko przy 3 × AAA.
2. **PY32F002A jest najtańszy i działa od 1,7 V** — pasuje do 2 × AAA, ma wystarczającą liczbę pinów i kanałów ADC. Prąd uśpienia 4,5–6 µA jest według bilansu z §6 pomijalny wobec poboru LED. **Kandydat nr 1. [PROPOZYCJA D-11]**
3. **ATtiny404** — LCSC ~0,91 USD przy 1000 szt.; TME ~1,93 PLN netto przy 3000 szt. (odczyt Codexa, `cost-estimation.codex.md`), czyli ~4× drożej niż PY32F002A. Najniższy prąd uśpienia i najlepsza dokumentacja. Kandydat zapasowy, gdyby PY32 okazał się problematyczny (dostępność, narzędzia, ADC).
4. **ATtiny402** — tylko dla wariantu stykowego z siecią R (5 I/O).
5. **PFS154** — bez ADC, odpada przy optyce; przy wariancie stykowym z cyfrowymi wejściami teoretycznie najtańszy, ale własne narzędzia programowania.

Różnica PY32 vs ATtiny404: ~1,45 PLN/egz. przy cenie TME, ~3,25 PLN przy cenie LCSC — w obu przypadkach porównywalna lub większa niż koszt całej optyki T-IR.

### 3.1. Bilans pinów

| Funkcja | Wariant optyczny 5 kanałów (T-IR) | Wariant stykowy z siecią R |
|---|---:|---:|
| Kanały detekcji (ADC) | 5 | 1 |
| Sterowanie IR (impuls) | 1 | 0 (lub 1 — zasilanie dzielnika) |
| Przyciski A, B (z wybudzeniem) | 2 | 2 |
| LED | 1 | 1 |
| Zasilanie fototranzystorów z GPIO (obowiązkowe — oświetlone fototranzystory pobierają prąd także przy wyłączonych emiterach, do ~1,5 mA przy 5 × 10 kΩ i 3 V) | 1 | 0 |
| Programowanie / debug | 2 (SWD w PY32: SWDIO + SWCLK; 1 w CH32V003/UPDI) | 1 |
| Czujnik okładki (rezerwa, element nie montowany) | 1 | 1 |
| **Razem I/O** | **13** (PY32F002A TSSOP20 ma 18) | **6–7** |
| Minimalny MCU | 14–20 nóżek | 8 nóżek (ATtiny402 ma dokładnie 5 I/O + UPDI) |

## 4. Schemat funkcjonalny (T-IR, jeden kanał z pięciu)

```text
 VCC ──────────────┬────────────────────────────┐
                   │                            │
                 PT_i (fototranzystor,         R_led_i (np. 220–330 Ω)
                   │   kolektor do VCC)         │
                   ├──── ADC_i (MCU)          IR_i (dioda 940 nm)
                   │                            │
                 R_pt (10–100 kΩ, dobór E1.1)   │
                   │                       ┌────┘ (anody/katody IR1..IR5 równolegle,
 GND ──────────────┴───────────────────────┤        każda z własnym rezystorem)
                                       Q_ir (N-MOSFET/NPN) <── GPIO IR_EN
```

- Pomiar: `raw_off = ADC(IR off)`, `IR_EN = 1`, odczekać czas ustalenia fototranzystora (dziesiątki µs, z karty katalogowej), `raw_on = ADC`, `IR_EN = 0`, sygnał = `raw_on − raw_off`.
- Fototranzystory można zasilać z GPIO zamiast VCC — wtedy zero upływu w uśpieniu i możliwość odłączenia kanałów (kosztem 1 pinu).
- Odczyt ratiometryczny (referencja ADC = VCC) — wynik nie zależy od napięcia baterii w pierwszym przybliżeniu; prąd diody IR zależy od napięcia (VCC − Vf), więc próg liczyć względem kalibracji przy starcie.
- **Uwaga konstrukcyjna:** przegroda optyczna między diodą a fototranzystorem w kasecie (bezpośrednie przenikanie IR przez okienko daje stały sygnał „jest język”). Do sprawdzenia w E1.1.

## 5. Zasilanie

| Opcja | Napięcie pracy | Zalety | Wady |
|---|---|---|---|
| **2 × AAA (propozycja)** | 3,2 V nowe → ~2,0–2,2 V koniec | Mniejsza kaseta, tańsza; bez stabilizatora | Mało zapasu dla LED: czerwona Vf ~1,8–2,0 V; zielona/niebieska nie zadziała przy końcu baterii; MCU musi pracować od ≤ 2,0 V |
| 3 × AAA | 4,8 V → ~3,0–3,3 V | Zapas dla każdej LED, pewna praca IR | Większa i droższa kaseta; > 3,6 V wyklucza część MCU 3,3 V |
| 2 × AA | jak 2 × AAA, 2–2,5× pojemność | Baterie AA nie mieszczą się w cylindrze małych części (niezw. EN IEC 62115) | Grubość kasety ~15 mm; masa |

- **Ochrona polaryzacji:** P-MOSFET w gałęzi dodatniej — spadek mV zamiast 0,2–0,3 V diody Schottky'ego. **Korekta za Codexem:** AO3401A ma gwarantowane R_DS(on) dopiero od |V_GS| = 2,5 V, a 2 × AAA schodzi do ~2,0 V. Dobrać tranzystor z R_DS(on) gwarantowanym przy |V_GS| ≤ 1,8 V albo zmierzyć spadek w całym zakresie na próbkach.
- **Prąd diod IR spada z baterią:** przy V_F ≈ 1,2 V i R = 220–330 Ω impuls przy 2,0 V to tylko ~2,4–3,6 mA na diodę. Progi liczyć względem kalibracji, a minimalny sygnał sprawdzić przy 2,0 V (E2.7). Jeśli za mało — mniejszy rezystor albo 3 × AAA.
- **Bez stabilizatora:** MCU, LED i czujniki zasilane wprost z baterii; ADC ratiometryczny.
- **Kondensatory:** 100 nF przy MCU + 10 µF na szynie (impulsy IR 25–50 mA).
- **Sygnał słabej baterii:** pomiar wewnętrznej referencji MCU względem VCC; poniżej progu — 3 mignięcia przy wybudzeniu i praca bez IR (D-07).

## 6. Bilans energii (szacunek przed pomiarem)

Założenia **[ZAŁOŻENIE]**: używanie 30 min/dzień; LED świeci 50% tego czasu przy 3 mA; MCU aktywny ~5% czasu przy ~2 mA (reszta w trybie uśpienia z wybudzaniem 20 Hz); IR 5 × 5 mA × 100 µs × 20 Hz; uśpienie 5 µA przez 23,5 h; bateria AAA alkaliczna ~800 mAh użytecznej pojemności do 1,0–1,1 V/ogniwo **[SZACUNEK, zależy od prądu i producenta]**.

| Składnik | Obliczenie | mAh/dzień |
|---|---|---:|
| LED | 3 mA × 0,25 h | 0,75 |
| MCU aktywny | 2 mA × 0,5 h × 5% | 0,05 |
| MCU czuwanie w trybie aktywnym | 0,05 mA × 0,5 h **[ZAŁOŻENIE]** | 0,03 |
| IR | 25 mA × 100 µs × 20 Hz = 50 µA × 0,5 h | 0,03 |
| Uśpienie | 5 µA × 23,5 h | 0,12 |
| **Razem** | | **~1,0** |

**Wynik:** ~800 dni przy 2 × AAA (szeregowo: pojemność jak jednego ogniwa). Nawet przy 10× gorszym uśpieniu (50 µA → 1,2 mAh/dzień) wychodzi > 1 rok. **Wniosek: prąd uśpienia rzędu kilku–kilkudziesięciu µA nie jest krytyczny**; dominuje LED. Pozwala to wybrać tańszy MCU o wyższym prądzie uśpienia. **[SZACUNEK — weryfikacja E3.2/E3.3]**

## 7. Firmware — struktura (bez implementacji)

- `core/` — czysta logika bez zależności sprzętowych: `decode_page(present_mask) → position | INVALID`, `lesson_output(position, a, b, latch_state)`, filtr stabilności. Testy jednostkowe na PC (np. CMake + prosty runner lub .NET/xUnit przez P/Invoke — do decyzji, preferuję testy w C dla zgodności z MCU).
- `hal/` — ADC, GPIO, uśpienie, timer — osobno dla Arduino (stanowisko) i docelowego MCU.
- Najpierw szkic Arduino do etapu 1 (CSV), dopiero potem firmware docelowy.

## 8. Rozważane, ale odrzucone

- **Fotorezystory** w produkcie: wolne (dziesiątki–setki ms), duży rozrzut, część typów z kadmem (CdS) — ograniczenia RoHS. Tylko na stanowisku.
- **Moduły TCRT5000 + LM393** w produkcie: komparator i potencjometr zbędne przy MCU; tylko na stanowisku.
- **Przetwornica step-up** (np. z 1 × AA): dodatkowy koszt i prąd spoczynkowy; nieuzasadnione przy 2 × AAA.
- **CR2032**: wykluczone (ryzyko połknięcia baterii pastylkowej).
