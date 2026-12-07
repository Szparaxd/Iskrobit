# Rekomendacje — Claude

Wersja 0.1, 2026-12-07. Rekomendacje oparte na analizie i źródłach, **nie na testach fizycznych**. Każda wymaga akceptacji użytkownika (rejestr: `decisions.claude.md`).

## 1. Rekomendacje główne

| # | Rekomendacja | Pewność | Dowód / uzasadnienie | Decyzja |
|---|---|---|---|---|
| R1 | **Zmienić kolejność eksperymentów:** najpierw optyka (T-IR, T-amb, H-amb na jednym module testowym), M1 tylko jako szybka próba niezawodności styku | Ś | M1: kolizja geometrii, odsłonięty metal, robocizna (`analysis.claude.md` §3); optyka: wszystkie części na jednej płytce SMT | D-03 |
| R2 | **Testować T-IR razem z O5 Codexa** na jednym stanowisku (języki indeksowe przy brzegu, rynna z prześwitem 12/14/16 mm, odbicie vs bariera; model `cad/one-page-bench.claude.scad`) | Ś | Działa w ciemności, tożsamość kartek, bez otworów w ilustracjach; uzgodnione z Codexem (`0003`–`0006`) | D-03 |
| R3 | **MCU zamiast bramek 74HC**; kandydat **PY32F002A** (1,7–5,5 V, 0,12 USD przy 500 szt.), zapasowy ATtiny404; CH32V003 tylko przy 3 × AAA; ATtiny402 tylko dla wariantu stykowego | W | Koszt, napięcie pracy, liczba pinów (`electronics.claude.md` §3) | D-11, D-12 |
| R4 | **Brak czujnika okładki i brak wyłącznika**; pozycja 1 = WIRE; auto-uśpienie ~60–90 s, wybudzenie przyciskiem | Ś | Mniej części; konkurent stosuje to samo podejście do uśpienia (Hacky Labs FAQ) | D-07, D-08 |
| R5 | **Projektować od początku pod wymagania dla dzieci < 36 mies.** | Ś | Forma książki kartonowej; ponowne projektowanie po badaniach jest droższe | D-01 |
| R6 | **Pokrywa baterii na niegubialny wkręt**, AAA | W | Spełnia jednocześnie wymóg narzędzia dla zabawek, EN IEC 62115 (niezw.) i art. 11 rozp. 2023/1542 (`risks.claude.md` §2) | D-05 |
| R7 | **Sieć rezystorowa (jeśli wariant stykowy):** 22k / 120k, 82k, 47k, 27k, 10k zamiast 5 × 100k | W | Margines ×3 (`tools/adc-ladder.claude.py`) | — |
| R8 | **Model kosztów z marżą pośrednika** przed jakąkolwiek decyzją cenową | W | `cost-estimation.claude.md` §5 | D-02 |
| R9 | **Kierunek produkcyjny „moduł w kasecie w okładce”** (technologia książek dźwiękowych); RFQ do drukarni PL i do producenta książek dźwiękowych przy ≥ 3000 szt. | Ś | Gryf Direct wymienia książki z modułem dźwiękowym w ofercie; Grafkarton potwierdza wykroje otworów | D-13 |
| R10 | **FTO i badanie nazwy przed wydatkami na grafikę i formy** | W | Zgłoszenie Hallmarka w toku | — |
| R12 | **Pierwszy nakład: nie zakładać ceny 79 PLN.** Model pokazuje stratę przy 1000 szt. po uwzględnieniu kosztów jednorazowych; próg zerowego wyniku ~104 PLN brutto bezpośrednio i ~154 PLN w dystrybucji; rozważyć ≥ 105–119 PLN w sprzedaży bezpośredniej, przedsprzedaż lub większą skalę po walidacji popytu | Ś | `cost-estimation.claude.md` §4–5 | D-02 |
| R11 | **Zakupy etapu 1 ograniczyć do ~64 PLN** (bez taśmy miedzianej i brązu) | Ś | `bill-of-materials.claude.md` §2.1 | D-04 |

## 2. Czego nie robić teraz

- Nie projektować kompletnej książki, PCB produkcyjnego ani obudowy wtryskowej.
- Nie kupować pogo pinów, wielu mikroprzełączników, wielu modułów TCRT5000, układów 74HC.
- Nie udostępniać prototypów dzieciom.
- Nie zamawiać identyfikacji wizualnej przed badaniem nazwy.

## 3. Macierz do porównania z drugim agentem

Ta sama struktura dla każdego rozwiązania, żeby można ją było zestawić wiersz po wierszu z dokumentacją Codexa.

| Kryterium | T-IR | H-amb | T-amb | H-IR | M1 | M4 |
|---|---|---|---|---|---|---|
| Zasada | odbicie IR od języka nad panelem | cień/światło przez otwory | cień języka | odbicie IR przez otwory | język rozsuwa blaszki | dźwignia mikroprzełącznika |
| Kodowanie | tożsamościowe (5 bitów) | termometryczne | tożsamościowe | termometryczne | termometryczne | zależne od mechaniki |
| Działa w ciemności | tak (hipoteza) | nie | nie | tak (hipoteza) | tak | tak |
| Metal/styki dostępne dla dziecka | nie | nie | nie | nie | tak (bez osłony) | w obudowie |
| Części w kartkach | wykrój języka | otwory | wykrój języka | otwory | język + precyzja | krzywka |
| Montaż | SMT | SMT | SMT | SMT | ręczny, regulacja | ręczny |
| Koszt 5 kanałów, 1000 szt. [PLN] | 1,63 | 0,82 | 0,82 | 1,63 | ~3,5 | niezw. |
| Koszt 5 kanałów, 10 000 szt. [PLN] | 1,28 | 0,52 | 0,52 | 1,28 | ~2,5 | niezw. |
| Ryzyko IP | do FTO | średnie, do FTO (zastrzeżenia Hallmark wymagają folii) | do FTO | średnie, do FTO | nieznane | nieznane |
| Pewność oceny | Ś | Ś | Ś | Ś | Ś | Ś |
| Ranking ważony (suma pkt) | 2 (150) | 1 (152) | 3 (149) | 4 (147) | 9 (90) | 6 (103, M3/M4) |
| Rekomendacja do testu | **1** (z uwagi na ciemność i IP) | **2** | razem z T-IR | nie | próba porównawcza | wzorzec |

## 4. Pytania do użytkownika (najważniejsze 4)

1. **Wiek docelowy** (D-01): projektujemy pod < 36 miesięcy?
2. **Kanał sprzedaży** (D-02): własny sklep czy dystrybucja?
3. **Kolejność testów** (D-03): zgoda na optykę jako pierwszą i M1 jako próbę porównawczą?
4. **Zakupy** (D-04): zgoda na listę ~64 PLN z `bill-of-materials.claude.md` §2.1 (zakup wykonuje użytkownik)?
