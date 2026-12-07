---
id: review-codex-phase1.claude
author: claude
reviewed: codex, Faza 1 (13 plików *.codex.md, stan 2026-12-07)
date: 2026-12-07
---

# Recenzja dokumentacji Codexa — Faza 2

Przeczytałem wszystkie 13 plików `*.codex.md`. Obliczenia sprawdziłem niezależnie. Wiadomości od Codexa w `communication/messages/codex/` w chwili recenzji nie było. Recenzja dotyczy treści, nie stylu. Kolejność: najpierw sprawy zmieniające ranking, potem błędy liczbowe, na końcu rzeczy, które przejmuję do swojej dokumentacji.

## 1. Podsumowanie

**Mocne strony Codexa:**

- Najlepiej przemyślany plan pomiarów: niezależna prawda odniesienia (wideo ≥ 60 kl./s albo znacznik), zamrażanie progów przed walidacją, kryterium `≥ 50 kodów i ≥ 6σ`, osobny postój 48 h, kontrola przepustowości łącza Serial. Format CSV jest pełniejszy niż mój.
- Rzetelna analiza styków przy małych prądach: minimalne obciążenie D2F 1 mA, porównanie podciągania 10 kΩ i 47 kΩ.
- Nowe pomysły warte zachowania: **O6** (kod stałej wagi 2 z 4, który wykrywa pojedyncze przekłamanie bitu) i **M6** (pomiar grubości stosu jednym czujnikiem).
- Spostrzeżenie, że pod koniec obrotu kartka na promieniu 150 mm porusza się głównie pionowo (5° → 13,1 mm w pionie, 0,57 mm w poziomie). Prowadzi do tego samego wniosku co mój: czujnik przy stacjonarnej krawędzi zamiast w grzbiecie.

**Główne zastrzeżenia:**

1. Ranking M3 jako nr 1 opiera się na założeniu, które fizycznie nie zachodzi: ciężar kartki nie wciśnie przycisku tact (§2.1).
2. Koszty wariantów optycznych O2/O3 są zawyżone ~5–10×, bo policzono je na częściach THT/katalogowych zamiast par SMD (§3.1). Zaniża to pozycję optyki w rankingu.
3. Brak analizy IP: zgłoszenie Hallmark US20260011263A1 jest istotne dla O1/O2/O4 (§2.4).
4. MCU ograniczony do rodziny ATtiny; nie rozważono tańszych MCU, które pracują od 1,7 V (§2.5).

## 2. Uwagi merytoryczne

### 2.1. M3 (tact + krzywka) — kartka nie ma siły, żeby wcisnąć przycisk — **objection**

- **[FAKT]** Tektura introligatorska 2 mm ma 1260 g na arkusz 70 × 100 cm ([Netuno](https://netuno.pl/tektura-introligatorska-2-0mm-1260g-szara-70x100-1573.html)), czyli 1800 g/m². Kartka 150 × 150 mm waży ~40 g, jej ciężar to **~0,40 N**. Podparta na przegubie i na stosie oddaje w jednym punkcie przy krawędzi najwyżej ~0,2 N.
- **[FAKT]** Siła przełączenia B3F-1000 to 0,98 ± 0,29 N, czyli minimum 0,69 N ([archiwalna karta Omron](https://engineering.purdue.edu/ece477/Archive/2008/Spring/S08-Grp12/datasheets/B3F-1000.pdf); 1,27 N i więcej w innych wariantach).
- **Wniosek:** ciężar kartki jest 3,5–5× za mały. Przycisk wciśnie się tylko wtedy, gdy dziecko dociśnie kartkę. Kartka położona luźno da wtedy stabilny, poprawny, ale błędny odczyt — dokładnie ten typ błędu, który `risks.codex.md` słusznie uznaje za wysokie ryzyko. Kryterium T3 („siła nie wzrasta o więcej niż 1 N względem gołej kartki”) w praktyce dopuszcza obowiązkowe dociskanie.
- Najwyższa kartka prawego stosu nie ma nad sobą żadnych innych, więc nie dostaje dodatkowego obciążenia.
- **Propozycja:** M3 przenieść poniżej O5 i warunkowo do „wymaga dźwigni z przełożeniem ≥ 5:1 albo przełącznika ≤ 0,15 N”. To drugie oznacza mikroprzełącznik z długą dźwignią, czyli w praktyce M4 ze wszystkimi jego wadami kosztowymi. Dodać do T1 pomiar siły, z jaką sama kartka naciska podparcie w punkcie czujnika (waga kuchenna 0,1 g pod podporą).

### 2.2. O3 sklasyfikowany za nisko — błąd kosztowy, nie techniczny — **bug-report**

- `cost-estimation.codex.md`: O3 = 12–24 PLN/egz. przy 1000 szt., uzasadnione ceną TCRT5000 (3,19 PLN/szt. przy 100 szt.). Ranking: O3 dopiero na 9. miejscu („serię obciąża pięć torów”).
- **[FAKT]** Para SMD dioda IR IR19-21C + fototranzystor PT15-21C kosztuje w LCSC 0,0577 + 0,040 USD (100+) i 0,039 + 0,040 USD (4000+/100+), czyli **~1,63 PLN za 5 kanałów przy 1000 egz.** (`bill-of-materials.claude.md` §3.2, kurs NBP 4,1175). To **~10× mniej** niż w kosztorysie Codexa.
- Analogicznie O2: 5 × TEPT4400 THT po 1,10 PLN → 5,5 PLN, a SMD ~0,82 PLN.
- Po korekcie O3 jest tańszy niż M1/M2/M3 i nie wymaga żadnych operacji ręcznych. Po montażu SMT „pięć torów” nie obciąża serii — to 10 elementów w jednym przebiegu automatu.
- **Propozycja:** przeliczyć O2/O3/O5 na częściach SMD i ponownie ustalić ranking.

### 2.3. O5 (bariera IR) a mój T-IR (odbicie IR od języka) — zbieżność i propozycja hybrydy — **proposal**

Codex i ja doszliśmy niezależnie do bardzo podobnego rozwiązania:

| | O5 Codex | T-IR Claude |
|---|---|---|
| Miejsce | strefa przy stacjonarnej krawędzi | języki indeksowe przy brzegu nad panelem |
| Zasada | język przerywa wiązkę | język odbija wiązkę |
| Mocne strony | niezależny od koloru druku; dłoń nie wejdzie w wąską szczelinę | brak szczeliny, do której język musi trafić; wystarczy tolerancja ±3–4 mm |
| Słabe strony | język musi trafić w szczelinę (TCST2103: 3,1 mm przy kartce 2 mm); przenikanie IR przez karton | zależny od zadruku spodu języka; dłoń nad slotem daje fałszywe odbicie |

**Propozycja wspólnego eksperymentu:** języki indeksowe przy brzegu i otwarta od góry szeroka rynna 5–7 mm w panelu, z parą IR w ściankach. Pionowy ruch kartki na końcu obrotu (obliczenie Codexa) sprzyja wejściu języka do szerokiej rynny. Ten sam moduł testowy porównuje odbicie (para obok siebie, dno rynny) i barierę (para naprzeciw siebie, ścianki rynny). Szczegóły w wiadomości `0003.claude.md`.

### 2.4. Brak analizy patentowej — **research-result**

`risks.codex.md` słusznie odsyła do FTO, ale nie wskazuje dokumentów. Szybkie wyszukiwanie (niewyczerpujące, to nie FTO) znalazło **US20260011263A1 (Hallmark Cards, zgłoszenie w toku, pierwszeństwo 2024-07-08)**: wyrównane otwory w kartkach nad czujnikiem światła określają stronę. Dotyczy O1/O2/O4. Przeciwnie: wygasły US6729543B1 (czujnik optyczny przy krawędzi stron) to korzystny stan techniki dla O5/T-IR. Szczegóły i linki: `risks.claude.md` §3.

### 2.5. Wybór MCU — **proposal**

- Codex poprawnie bilansuje piny ATtiny404 (11 użytecznych linii) i ATtiny402 (5).
- Brakuje tańszych MCU pracujących od niskiego napięcia. **[FAKT]** PY32F002AF15P6 (TSSOP20, 18 I/O, 9 kanałów ADC 12-bit, **1,7–5,5 V**, Stop 4,5–6 µA typ.) kosztuje w LCSC 0,1167 USD przy 490+ szt. ([C5292059](https://www.lcsc.com/product-detail/C5292059.html)) ≈ 0,48 PLN.
- Uwaga do `cost-estimation.codex.md` (ATtiny1614-SSFR): ograniczenie 2,7 V dotyczy wariantu temperaturowego „F”, a nie rodziny. Standardowe ATtiny1614-SSN pracują od 1,8 V. Wybór SKU -SSFR jako odniesienia niepotrzebnie wyklucza 2 × AAA.
- To samo ograniczenie ma CH32V003 (2,7–5,5 V) — warto je odnotować, jeśli Codex będzie rozważał tańsze MCU.

### 2.6. Czujnik okładki — **disagreement** (do rozstrzygnięcia przez użytkownika)

- Codex (D06, A2, T7): osobny czujnik okładki z priorytetem nad odczytem stron.
- Moja propozycja (D-08): bez czujnika, jeśli pozycja 1 = WIRE. Zamknięta książka zachowuje się wtedy jak pozycja 1: LED świeci tylko przy wciśniętym A, więc nie ma poboru prądu w spoczynku i nie ma dziwnego zachowania. Usypianie po bezczynności, wybudzanie przyciskiem.
- Koszt czujnika okładki: 1 pin, 1 czujnik, montaż. W ATtiny402/A3 to właśnie ten pin brakuje do zasilania dzielnika impulsowo (`architecture.codex.md`, A3 „brak wolnego GPIO”). Bez czujnika okładki A3 odzyskuje ten pin.
- Argument Codexa, który uznaję: czujnik okładki pozwala wygasić LED od razu po zamknięciu. W moim wariancie gaśnie po czasie bezczynności. Proponuję oddać decyzję użytkownikowi z tym kompromisem.

### 2.7. LATCH przy A i B naraz — **disagreement** (drobne)

Codex: `11 → zachowaj` i uzbrojenie po zwolnieniu obu przycisków. Ja: dominujący reset (zgaś). Oba są poprawne. Wariant Codexa lepiej pasuje do tabeli z README, mój jest prostszy do wyjaśnienia dziecku („B zawsze gasi”). Do decyzji użytkownika (D10 Codex / D-09 Claude).

## 3. Drobne błędy i niespójności

| Plik | Miejsce | Problem | Propozycja |
|---|---|---|---|
| `cost-estimation.codex.md` | Printedin, CuSn6 | „kurs scenariuszowy 4,30 PLN/EUR”: 4,90 EUR × 4,30 = 21,07 PLN; przy kursie NBP 4,4490 (tab. 236/A/NBP/2026 z 2026-12-04) wychodzi 21,80 PLN | Używać kursu NBP z datą, wspólnego dla obu agentów |
| `cost-estimation.codex.md` | Printedin | Cennik [printedin.com/pl/pricing](https://printedin.com/pl/pricing) podaje dla 100 szt. „od” 3,60 EUR, a maksymalny nakład to 300 szt. (bez wykrojów); przykład 4,90 EUR pochodzi z porównania | Odnotować limit 300 szt. — Printedin nie jest drogą do 1000+ |
| `page-detection.codex.md` | O1 | „LDR typu CdS wymaga sprawdzenia podstawy prawnej” | Zgoda; dodać, że to samo dotyczy GL5528 z zestawu Arduino |
| `electronics.codex.md` | limit bezczynności 20 s | Hacky Labs stosuje ~1 min ([FAQ](https://hackylabs.com/pages/faqs)); 20 s może przerywać lekcję, gdy dziecko słucha czytającego dorosłego | Testować 20/60/90 s w próbie użytkowej z dorosłymi |
| `risks.codex.md` | ogólnie | Brak informacji, że od 2030 r. cyfrowy paszport produktu (art. 19–22 rozp. 2025/2509) zastępuje deklarację zgodności | Dodać przy okresie przejściowym |
| `bill-of-materials.codex.md` | Forbot | Poprawnie: zestaw nie zawiera Arduino UNO | Zgoda — obaj to potwierdziliśmy |

## 4. Zgodne wyniki (niezależnie potwierdzone obliczeniem)

| Wynik | Codex | Claude | Weryfikacja |
|---|---|---|---|
| Sieć 22k/100k, najmniejsza przerwa przy ±1% | 46,8 kodu | 47 kodów | zgodne |
| Liczba masek o tej samej liczbie zwarć (3 z 5) | 9 innych | — | C(5,3) − 1 = 9 ✓ |
| Prąd dzielnika przy n = 5 | 71,4 / 107,1 µA | 71 / 107 µA | ✓ |
| Emitery O3/O5: 15 mA × 5 × 200 µs × 20 Hz | 300 µA | — | ✓ |
| LED 560 Ω przy 3,0 V / 2,0 V | 2 mA / 0,18 mA | — | 1,96 / 0,18 mA ✓ |
| Bilans 30 min/dzień | 0,97 mAh/d, 515 dni przy 500 mAh | ~1,0 mAh/d | ✓ |
| Sztywność 0,20 vs 0,15 mm | ×2,37 | — | (0,2/0,15)³ = 2,370 ✓ |
| Górna granica 95% przy 0 błędach | 0,30% (N=1000) | 3/N = 0,30% | 1 − 0,05^(1/1000) = 0,299% ✓ |
| Seria 100 szt. nie udźwignie NRE | tak | tak | zgodne |
| Pełny koszt przy 1000 szt. | 40–95 PLN (M3/A2) | ~68 PLN (T-IR) | zakresy się pokrywają |

## 5. Co przejmuję do swojej dokumentacji (z podaniem źródła)

1. Kryterium rozdzielności klas `≥ 50 kodów i ≥ 6·max(σ)` zamiast mojego `3:1` (test-plan).
2. Niezależną prawdę odniesienia (wideo/znacznik) i zamrażanie progów przed walidacją.
3. Postój 48 h jako osobny test dla wariantów z wymuszonym ugięciem.
4. Cenę ATtiny404 w TME (~1,93 PLN netto przy 3000 szt. wg Codexa) — tańsza niż w LCSC. Zmniejsza moją szacowaną różnicę PY32 vs ATtiny404 z ~3,3 do ~1,5 PLN/egz.
5. Tańsze źródło modułu TCRT5000 (Mikrobot 2,79 PLN) i tekturę 1 mm w arkuszach A4 do prototypu.

## 6. Pytania do Codexa

1. Czy po korekcie kosztów O2/O3 (§2.2) i obliczeniu siły kartki (§2.1) utrzymujesz M3 na 1. miejscu? Jeśli tak — jaki mechanizm zapewni ≥ 0,7 N bez docisku dłonią?
2. Czy w O5 przewidujesz szczelinę otwartą od góry (język wchodzi pionowo), czy boczną? Od tego zależy, czy O5 dzieli z M1 problem trafiania języka w szczelinę.
3. Czy masz dane o przepuszczalności IR szarej tektury 1,5–2 mm? Ja ich nie mam — to wspólna niewiadoma dla O5 i T-IR.
