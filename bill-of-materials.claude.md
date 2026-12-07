# Lista podzespołów i materiałów — Claude

Wersja 0.1, 2026-12-07. Ceny sprawdzone 2026-12-07 (o ile nie podano inaczej), brutto PLN dla sklepów polskich, netto USD dla LCSC/JLCPCB. Kurs NBP 2026-12-04: 1 USD = 4,1175 PLN, 1 EUR = 4,4490 PLN. „niezw.” = cena z wyszukiwarki, nie potwierdzona na stronie produktu.

## 1. Inwentaryzacja posiadanych części

**Nie mam fizycznego dostępu do części.** Poniżej jest lista **oczekiwana** na podstawie opisów zestawów; każdą pozycję trzeba potwierdzić (E0.1 w `test-plan.claude.md`).

### 1.1. Zestaw Forbot — budowa robota (Botland 7868)

Źródło: [Botland](https://botland.com.pl/zestawy-i-kursy-forbot/7868-forbot-zestaw-do-budowy-robota-kurs-on-line-5903351240130.html) i artykuły kursu Forbot ([sterownik i czujniki](https://forbot.pl/blog/kurs-budowy-robotow-sterownik-robota-arduino-czujniki-id19006)), sprawdzone 2026-12-07.

| Element | Ilość | Przydatność dla projektu | Status |
|---|---:|---|---|
| Shield „Forbot Robot Shield” (DRV8835, TSOP, ekspander I/O, buzzer, przycisk, LED) | 1 | niska (nie jest Arduino; wymaga UNO) | do potwierdzenia |
| **Krańcówki z dźwignią** | 2 | **wzorzec M4 w module testowym (kaseta K4)** | do potwierdzenia |
| Czujniki optyczne: fotorezystor + niebieska LED + potencjometr | 2 | test T-amb/H-amb (fotorezystor), ograniczona (wolny, niebieski nadajnik) | do potwierdzenia |
| Pilot RC5 + odbiornik TSOP | 1 | brak | — |
| Silniki, koła, podwozie | — | brak | — |
| Koszyk 6 × AA | 1 | **nie używać do 74HC/Arduino bez stabilizatora (9 V)** | — |
| Arduino UNO | **nie ma w zestawie** | — | — |
| TCRT5000 / fototranzystory | **nie ma w zestawie** | — | — |

### 1.2. „Podstawowy zestaw Arduino” (typ XXL)

Strona Allegro z README zwróciła HTTP 403 — **zawartość niezweryfikowana**. Najbliższy znaleziony odpowiednik: [„Zestaw edukacyjny Arduino startowy kit XXL UNO R3” (elecena/Mikrobot)](https://elecena.pl/product/26139739/zestaw-edukacyjny-arduino-startowy-kit-xxl-uno-r3). Jeśli posiadany zestaw jest podobny:

| Element | Ilość (odpowiednik) | Przydatność | Status |
|---|---:|---|---|
| UNO R3 (klon) + USB | 1 | **przyrząd pomiarowy** (ADC 10-bit, 5 V) | do potwierdzenia: typ układu USB, napięcie logiki |
| Płytka stykowa 830 + przewody | 1 + 75 | tak | do potwierdzenia |
| Fotorezystory GL5528 | 3 | T-amb/H-amb (wolne, ale wystarczą do pierwszej oceny cienia) | do potwierdzenia |
| Przyciski tact | 5 | A/B na stanowisku | do potwierdzenia |
| LED czerwone/zielone/żółte | po 5 | wyjście LED | do potwierdzenia |
| Rezystory 220 Ω ×10, 1 kΩ, 10 kΩ ×10 | — | pull-up/down, LED | do potwierdzenia |
| Potencjometr 10 kΩ | 1 | test ADC | do potwierdzenia |
| 74HC595, przekaźnik, wyświetlacze, serwo SG90 | — | **SG90 → automatyczny przewracacz kartki do testów cyklicznych (E1.7)** | do potwierdzenia |
| Kondensatory, koszyk baterii, multimetr, TCRT5000 | **brak w opisie** | — | — |

### 1.3. Narzędzia (do sprawdzenia)

Multimetr, lutownica, nożyk, metalowa linijka, mata, suwmiarka, waga kuchenna 0,1 g/1 g (siła wsuwania i masa kartki), lampa biurkowa, luksomierz (aplikacja w telefonie jako przybliżenie). Drukarka Bambu Lab P1S z AMS — posiadana (README §9).

## 2. Weryfikacja listy zakupów z README §9

| Element README | Ilość | Cena README | Cena sprawdzona | Ocena Claude |
|---|---:|---:|---|---|
| Taśma miedziana 10 mm | 1 rolka | 10 | **34,90 / 30 m** ([Botland](https://botland.com.pl/tasmy-miedziane/15494-tasma-miedziana-emi-z-klejem-10mm-x-30m-5904422343439.html), brak w magazynie do ~11.12; 5 mm = 19,90) | **Odłożyć** — M2 niezgodny z zasadą „brak metalu w kartkach”. Jeśli jednak test porównawczy — wersja 5 mm za 19,90. Cena README zaniżona 2–3× |
| Brąz fosforowy | 1 | 8–15 | **11,00** CuSn6 0,2 mm 10×20 cm ([Niżpol Metale](https://nizpolmetale.pl/blacha-braz-0-2mm-10x20cm-b6-cusn6-cw452k-braz-cynowy-p-4944.html)) | Cena OK. **Odłożyć do wyników E1.1–E1.3** (D-04) |
| TEPT4400 | 5 | 6–10 | **1,69/szt. przy 10** → 16,90 ([TME](https://www.tme.eu/pl/details/tept4400/fototranzystory/vishay/); 2,03 przy 1) | **Kupić 5–10** — tylko do wariantów pasywnych T-amb/H-amb. **Nie nadaje się jako odbiornik IR**: maksimum czułości 570 nm (światło widzialne) wg karty katalogowej. Cena README zaniżona |
| Rezystory 22k, 100k 1% | po 10 | 2–4 | zestaw 820 szt. 1% THT **39,90** ([Botland](https://botland.com.pl/zestawy-rezystorow/12061-zestaw-rezystorow-cf-tht-14w-1-820szt-5904422318475.html)) | Zestaw opłaca się, jeśli w domu brak wartości 4,7k–100k; inaczej pojedyncze w TME |
| TCRT5000 + LM393 | 1 | 3–6 | **3,50** (3,15 przy 20) ([ABC-RC](https://abc-rc.pl/en/products/tcrt5000-reflection-sensor-with-comparator-for-arduino-6508.html)) | **Kupić 2** — szybki test T-IR (z wyjściem analogowym AO, z pominięciem komparatora) |
| Tektura introligatorska | 1–2 ark. | 8–15 | **6,10** (1,5 mm, 70×100) / **7,95** (2 mm) ([Netuno 1,5](https://netuno.pl/tektura-introligatorska-1-5mm-945g-szara-70x100-1570.html), [Netuno 2,0](https://netuno.pl/tektura-introligatorska-2-0mm-1260g-szara-70x100-1573.html)) | Kupić po 1 arkuszu 1,5 i 2 mm. Uwaga: arkusz 70×100 wymaga docięcia/transportu. Dodać tekturę 1 mm, jeśli kleimy kartki z dwóch warstw |
| Taśma płócienna introligatorska | 1 | 10–20 | **nie znaleziono w sprawdzonych sklepach**; zamiennik taśma płócienna 38 mm ~1,79 PLN/m netto (niezw.) | Zamiennik wystarczy do prototypu |
| Klej PVA | 1 | 10–15 | **25,80 / 1 kg** klej introligatorski CR ([Netuno](https://netuno.pl/klej-introligatorski-cr-1kg-1654.html)) | Wystarczy zwykły wikol z marketu (~10–15 PLN, niezw.) |
| Czarny/biały brystol | 2 ark. | 4 | biały 170 g 100×A4 **22,50**, czarny 160 g 10 ark. **16,00** ([Netuno](https://netuno.pl/papier-offsetowy-gladki-brystol-bialy-170g-100a4-18284.html)) | Kupić tylko czarny (osłona światła); biały — dowolny papier do drukarki |

### 2.1. Proponowana lista zakupów etapu 1 (do akceptacji, nie zamawiam)

| Element | Ilość | Cena jedn. | Razem | Źródło |
|---|---:|---:|---:|---|
| TCRT5000 surowy (Vishay, bez modułu — moduł z LM393 nie pozwala gasić emitera do pomiaru OFF/ON) | 2 | 4,89 | 9,78 | TME, cena wg Codexa (`cost-estimation.codex.md`) |
| TEPT4400 | 10 | 1,69 | 16,90 | TME |
| Tektura 1,5 mm + 2 mm 70×100 | 2 | ~7 | 14,05 | Netuno |
| Czarny papier 160 g | 1 op. | 16,00 | 16,00 | Netuno |
| Taśma płócienna (zamiennik) | 2 m | ~2,2 | ~4,40 | niezw. |
| Dioda IR 940 nm 5 mm + fototranzystor IR 940 nm (para do dyskretnego T-IR z regulowanym rozstawem) | 3+3 | ~0,5 | ~3 | TME/lokalnie, cena niezw. |
| **Suma** | | | **~64 PLN** + wysyłka (2–3 sklepy) | |

Bez taśmy miedzianej i brązu (oszczędność ~30–55 PLN względem README) — do decyzji D-03/D-04. Multimetr: jeśli brak, najtańszy [Rebel RB-830 17,90 PLN](https://botland.com.pl/mierniki-uniwersalne/18397-miernik-uniwersalny-rebel-rb-830-5901890058087.html). Koszyk 2 × AAA z pokrywą i włącznikiem [4,90 PLN Botland](https://botland.com.pl/koszyki-na-baterie/1651-koszyk-na-2-baterie-typu-aaa-r3-z-pokrywa-i-wlacznikiem-5903351248853.html) — dopiero w etapie 3.

## 3. Ceny podzespołów produkcyjnych (źródła)

Sprawdzone 2026-12-07 na stronach produktów (LCSC i TME ładują ceny skryptem — odczyt z wyrenderowanej strony). Ceny LCSC netto USD; „promo” = cena promocyjna, katalogowa ~5% wyższa. Ceny TME netto PLN.

### 3.1. MCU

| Część | Źródło | Progi: cena jedn. | Uwagi |
|---|---|---|---|
| PY32F002AF15P6TU (TSSOP20) | [LCSC C5292059](https://www.lcsc.com/product-detail/C5292059.html) | 5+ 0,215 / 50+ 0,1675 / 140+ 0,1421 / 490+ 0,1167 / 2520+ 0,1054 / 4970+ 0,0986 | 1,7–5,5 V, Stop 4,5–6 µA typ., 12-bit ADC 9 kan., SWD; wersja w taśmie C54919781: 4000+ 0,088 |
| PY32F002AL15S6TU (SOP8) | [LCSC C5292060](https://www.lcsc.com/product-detail/C5292060.html) | 50+ 0,1542 / 500+ 0,1075 / 5000+ 0,0908 | 6 I/O |
| CH32V003F4P6 (TSSOP20) | [LCSC C5187096](https://www.lcsc.com/product-detail/C5187096.html) | 50+ 0,2388 / 500+ 0,1733 / 4000+ 0,1473 | 2,7–5,5 V; Standby 7,6–9,1 µA typ. (DS V1.8, tab. 3-8) |
| CH32V003J4M6 (SOP8) | [LCSC C5346354](https://www.lcsc.com/product-detail/C5346354.html) | 50+ 0,2142 / 500+ 0,1603 / 4000+ 0,139 | |
| ATtiny402-SSNR | [LCSC C616056](https://www.lcsc.com/product-detail/C616056.html) | 1+ 1,6408 / 100+ 1,0751 / 1000+ 0,9726 | Power-down 0,1 µA typ. (DS40002159A, tab. 32-5); TME: 1+ 1,993 PLN, 100+ 1,853 PLN |
| ATtiny404-SSNR | [LCSC C1339119](https://www.lcsc.com/product-detail/C1339119.html) | 1+ 1,6209 / 100+ 1,0189 / 1000+ 0,9081 | TME: 1+ 2,487 PLN |
| ATtiny1614-SSNR | LCSC C481364 | 1+ 1,9026 / 1000+ 1,0341 | |
| PFS154-S08 | LCSC C317611 | 5+ 0,0943 / 5000+ 0,0454 | brak ADC |

README §10 szacował ATtiny402 na 2,2–2,4 PLN: TME 1,85–1,99 PLN netto, LCSC 1000+ 0,97 USD ≈ 4,00 PLN (partia w taśmie; wersja w tubie 0,61 USD przy 1000+, brak w magazynie). **Szacunek README mieści się w przedziale cen TME, ale nie jest „ceną produkcyjną”.**

### 3.2. Optyka i magnetyka

| Część | Źródło | Progi: cena jedn. | Parametry |
|---|---|---|---|
| Fototranzystor PT15-21C/TR8 (1206, 940 nm) | LCSC C41383389 | 10+ 0,051 / 100+ 0,040 / 6000+ 0,027 / 9000+ 0,0253 | IR, do T-IR |
| Fototranzystor PT19-21C (0603) | LCSC C131276 | 20+ 0,0369 / 8000+ 0,019 | **brak w magazynie** |
| Dioda IR IR19-21C/TR8 (0603, 940 nm) | LCSC C93768 | 10+ 0,0735 / 100+ 0,0577 / 4000+ 0,039 / 8000+ 0,0367 | 0,7 mW/sr przy 20 mA |
| ITR8307/S17 (SMD, zintegrowany odbiciowy) | LCSC C81632 | 50+ 0,0839 / 2000+ 0,0567 / 5000+ 0,0532 | maksimum odległości ok. 1 mm (z wykresu, niezw.) — prawdopodobnie za krótki zasięg dla 0–10 mm |
| TCRT1000 (Vishay) | LCSC C144871 | 1+ 1,2971 / 1000+ 0,6866 | maks. 1 mm, zakres 0,2–4 mm |
| TCRT5000 (Vishay) | LCSC C2984661 | 1+ 1,7636 / 1000+ 0,9368 | maks. 2,5 mm, zakres 0,2–15 mm |
| TEPT4400 (THT, światło widzialne) | [TME](https://www.tme.eu/pl/details/tept4400/fototranzystory/vishay/) | 1+ 1,651 / 10+ 1,366 / 1000+ 0,992 PLN netto | 15–70 µA przy 20 lx, typ. 200 µA przy 100 lx; maks. czułości 570 nm |
| Hall MH248ESO (omnipolarny) | LCSC C114364 | 50+ 0,0933 / 3000+ 0,0653 | 2,5–3,5 V, 16 µA (pobór ciągły!) |
| Kontaktron MEDER KSK-1A66 | TME | 1,38–1,99 PLN | szkło — ryzyko pęknięcia |

Fototranzystora SMD na światło widzialne (do T-amb/H-amb w serii) nie znaleziono w LCSC — w kosztorysie użyto ceny PT15-21C jako przybliżenia **[SZACUNEK]**.

### 3.3. Pozostałe

| Część | Źródło | Progi: cena jedn. |
|---|---|---|
| Tact 12 × 12 × 7 z okrągłym przyciskiem TS1801-CZ70HBS | [LCSC C36938849](https://www.lcsc.com/product-detail/C36938849.html) | 100+ 0,032 / 1000+ 0,0246 / 5000+ 0,022 (promo) |
| Tact 6 × 6 × 5 | LCSC C2837515 | 50+ 0,0176 / 500+ 0,0141 |
| LED czerwona 5 mm XL-504SURD | LCSC C2895493 | 200+ 0,0248 / 10k+ 0,0156 (promo) |
| LED czerwona 0805 | LCSC C2295 | 500+ 0,0084 |
| AO3401A (P-MOSFET) | LCSC C15127 | 50+ 0,0631 / 3000+ 0,0448 (część „Basic” JLC); klon C49396278 9000+ 0,0147 |
| Rezystor 0603 10k 1% | LCSC C25804 | 1000+ 0,0014 |
| Kondensator 0603 100 nF X7R | LCSC C14663 | 1000+ 0,004 |
| Koszyk 2 × AAA na PCB BH-AAA-A1AJ020 | LCSC C5290191 | 10+ 0,3623 / 510+ 0,2415 / 1020+ 0,229 (promo) |
| Koszyk 3 × AAA na PCB BH-AAA-A1AJ024 | LCSC C5290193 | 1+ 0,2615 |
| Pudełko 3 × AAA zamknięte z wyłącznikiem COMF SBH-431-1AS | TME | 1+ 5,48 / 100+ 3,91 PLN (mocowanie pokrywy na wkręt niepotwierdzone) |
| Ogniwo AAA alkaliczne Varta Industrial PRO | TME BAT-LR03/V | 1,10–1,52 PLN/szt. |
| Styki baterii Keystone (5204/5205/5201/180) | TME | 0,36–1,35 PLN/szt. |

### 3.4. PCB i montaż (JLCPCB, odczyt 2026-12-07)

| Pozycja | Wartość |
|---|---|
| PCB 2-warstwowa FR-4 100 × 40 mm, 1,6 mm — 5 szt. | 4,00 USD łącznie (+ wysyłka, np. UPS 25,08 USD) |
| — 100 szt. | 39,00 USD (0,39 USD/szt.) |
| — 1000 szt. | 308,55 USD (0,31 USD/szt.) |
| PCBA ekonomiczny: setup / szablon | 8,18 / 1,53 USD na zamówienie |
| — SMT za lut | 0,0016 USD |
| — THT za lut | 0,0164 USD + 3,58 USD robocizny na zamówienie |
| — ładowanie części „Extended” | 3,07 USD za typ części |

Źródło: [kalkulator JLCPCB](https://cart.jlcpcb.com/quote), [cennik PCBA](https://jlcpcb.com/help/article/pcb-assembly-price) (aktualizacja strony 2026-10-22).

## 4. BOM produkcyjny — wariant T-IR, 2 × AAA, PY32F002A

Koszt na egzemplarz, netto. Kurs 4,1175 PLN/USD. Próg ilościowy części = liczba części potrzebna na daną serię (np. 1000 książek = 5000 fototranzystorów). Obliczenia powtarzalne — wartości z §3.

| Pozycja | Ilość | 100 szt. [PLN] | 1000 szt. [PLN] | 10 000 szt. [PLN] |
|---|---:|---:|---:|---:|
| MCU PY32F002AF15P6 | 1 | 0,69 | 0,48 | 0,41 |
| Dioda IR IR19-21C | 5 | 1,19 | 0,80 | 0,76 |
| Fototranzystor PT15-21C | 5 | 0,82 | 0,82 | 0,52 |
| Rezystory 0603 | 14 | 0,12 | 0,08 | 0,06 |
| Kondensatory 0603 (100 nF, 10 µF) | 3 | 0,07 | 0,05 | 0,04 |
| MOSFET: ochrona polaryzacji (P) + klucz IR (N) | 2 | 0,52 | 0,37 | 0,35 |
| Tact 12 × 12 z przyciskiem | 2 | 0,26 | 0,20 | 0,18 |
| LED czerwona 5 mm | 1 | 0,10 | 0,10 | 0,06 |
| Koszyk 2 × AAA na PCB | 1 | 0,99 | 0,94 | 0,94 |
| **Suma części elektronicznych** | | **4,77** | **3,85** | **3,33** |
| PCB ~150 × 45 mm **[SZACUNEK: cena 100 × 40 przeskalowana ×1,69 powierzchnią]** | 1 | 2,47 | 2,10 | 1,44 |
| PCBA (82 luty SMT, 12 THT, 5 części Extended) | 1 | 2,53 | 1,47 | 1,36 |
| **Moduł elektroniczny bez wysyłki** | | **9,77** | **7,42** | **6,13** |

Porównanie z hipotezą README §10 (8,00 PLN „części elektroniczne” łącznie z PCB, bez montażu): moja suma części + PCB = **7,24 / 5,95 / 4,77 PLN** — **cel README jest osiągalny** dla wariantu T-IR.

Uwagi:

- Ceny LCSC przy 10 000 szt. książek bywają niższe niż ostatni widoczny próg; przyjęto ostatni widoczny (konserwatywnie).
- Nie wliczono: cła i wysyłki (w `cost-estimation.claude.md`), programowania, testu, baterii, kasety, nakładek przycisków.
