# Architektura Iskrobit na etapie prób

Rekomendowana architektura badawcza A0 używa jednej kartki, stacjonarnej kasety czujnika, wejścia odczytu i niezależnej informacji o rzeczywistym położeniu kartki. Architektura produkcyjna A2 jest punktem odniesienia do szacunków. Wybór docelowy zależy od wyników mechaniki i pojemności kosztowej produktu.

```mermaid
flowchart LR
    M[Kartonowy element ruchomy] --> S[Kaseta detekcji]
    S --> R[Odczyt surowy i ocena poprawności]
    C[Czujnik okładki] --> R
    R --> P[Pozycja ustalona]
    A[Przyciski A i B] --> L[Reguła lekcji]
    P --> L
    L --> D[LED]
    B[Zasilanie] --> R
    B --> D
```

Mechanika dostarcza dwa stabilne stany w próbce i pięć sygnałów kart w wariancie narastającym. Sterownik operuje na stanach `closed`, `transition`, `valid`, `fault`. Identyfikator rozkładówki obowiązuje wyłącznie w `valid`. W stanie `transition` można chwilowo utrzymać ostatnią LED, maksymalnie 200 ms od utraty stabilnej maski. Przy starcie, zamknięciu i awarii LED gaśnie. Okładka ma priorytet nad odczytem stron. Odbywająca się w ruchu zmiana maski nie zmienia zatrzasku lekcji. Przycisk pozostawiony wciśnięty na przejściu daje zwykły odczyt poziomu dla bramek. Dla lekcji pamięci rekomendowane jest uzbrojenie dopiero po zwolnieniu obu przycisków po wejściu w tryb. Decyzje o lekcji i limicie bezczynności są otwarte.

| ID | Elementy, zasada i montaż | Zalety, wady i ryzyka | Energia, trwałość i weryfikacja |
|---|---|---|---|
| A0 · Arduino | Gotowa płytka i USB, płytka stykowa, pełny odczyt GPIO/ADC, CSV. Łatwy montaż badawczy, kłopotliwa integracja gotowej płytki w małym panelu. | Rozsądny przyrząd na stole. Regulatory, LED zasilania i interfejs USB zwiększają koszt, rozmiar i prąd. Przewody na płytce stykowej są podatne na poluzowanie. | Przewidywany pobór rzędu kilkunastu–kilkudziesięciu mA w zależności od modelu, do pomiaru na USB. Trwałość odpowiednia na stole po odciążeniu przewodów. Zweryfikować model i stabilność logowania. Pewność wysoka dla roli badawczej, średnia dla poboru. |
| A1 · Bramki CMOS | SN74HC00, selektor 74HC151 lub zweryfikowana kaskada SPDT, kodowanie selekcji, stan przejścia, blokada pamięci, odsprzęganie, sterowanie LED. Montaż średni do trudnego. | Autentyczne sprzętowe bramki i brak programowania. Więcej punktów montażu, trudniejsze zatrzymanie błędnej maski, debounce i wygaszanie w razie awarii. Pełny koszt zależy też od wybranego czujnika. | Statyczny prąd CMOS jest mały przy ustalonych wejściach. Prąd podciągnięć oraz LED składa się na dodatkowe obciążenie. Trwałość elektroniki zależy też od mechaniki i liczby połączeń. Test tablic, obu aktywnych wejść i zakłóceń przy selekcji. Pewność wysoka dla realizowalności, niska dla ceny całego układu. |
| A2 · MCU 14 pinów | ATtiny404 jako odniesienie funkcjonalne albo dostępny odpowiednik z ADC i co najmniej 10 liniami użytkowymi. Pięć niezależnych kanałów, okładka, A, B, LED, UPDI, opcjonalne sterowanie wzbudzeniem. Jedna płytka montowana seryjnie z punktami testowymi. | Rozróżnia pełną maskę, pozwala zmieniać algorytm, ograniczyć pobór energii i prowadzić test produkcyjny. Dostępność dokładnego SKU, programowanie i walidacja oprogramowania są kosztami projektu. | Budżet roboczy całego urządzenia do 20 µA zamkniętego i do 1 mA średnio w aktywnym scenariuszu, do pomiaru. Przewidywana dobra trwałość nieruchomej PCBA. Test prądu, resetu, wybudzania i każdego kanału. Pewność wysoka dla bilansu pinów, średnia dla kosztu i prądu. |
| A3 · MCU 8 pinów i ADC | ATtiny402, okładka, A, B, LED, jeden ADC, UPDI i tor rezystorowy. Pięć linii użytkowych po rezerwacji UPDI. Pomiar ciągły lub dodatkowe sprzętowe sterowanie zasilaniem dzielnika. Montaż średni. | Mniejsza obudowa i potencjalnie tańsza część. Jednakowe rezystory tracą identyfikację styków. Brak wolnego GPIO do bezpośredniego włączania dzielnika przy pełnym zestawie funkcji. Rezystory ważone wprowadzają nakładające się klasy lub zbyt mały margines, jeżeli dobór jest przypadkowy. | Dzielnik ciągły dodaje do 71 µA przy 3 V, z zachowaniem 5 zwarć. Trwałość PCBA podobna do A2, a tolerancje toru sensora większe. Sprawdzić 32 kombinacje, temperaturę, baterię, styki wysokooporowe, wybudzanie. Pewność wysoka dla ograniczeń, niska dla oszczędności netto. |

Koszt jednego prototypu oraz nakładów 100, 1 000 i 10 000 szt. dla A0–A3 podano w [kosztorysie](cost-estimation.codex.md). Wyjść push-pull bramek nie łączy się razem. Selekcja bez MCU wymaga zdefiniowanego stanu przy zaniku styku, drganiach oraz przełączaniu kilku kartek. W prostej realizacji odrębne funkcje NOT, AND, OR i XOR wymagają odpowiednio 1, 2, 3 i 4 NAND, WIRE przewodu, a komórka SR dodaje dwie NAND z aktywnymi niskimi wejściami. Współdzielenie inwersji A i sygnału `NAND(A,B)` oszczędza dwie bramki w tym rozkładzie. Reset, blokada i selekcja pozostają do zaprojektowania. [TI SN74HC00](https://www.ti.com/product/SN74HC00), [Microchip tabela peryferiów](https://onlinedocs.microchip.com/oxy/GUID-5A56DB3A-31E1-4F46-984F-39186535C84E-en-US-7/GUID-A4EB985D-1051-4368-8954-5312E09D1926.html).

**Ranking.** A0 prowadzi na stanowisku badawczym. Dla serii kolejność to A2, A3 po wykazaniu realnej oszczędności i poprawnej diagnostyki, A1 w przypadku potwierdzenia wartości dydaktycznej i dopuszczalnego kosztu, A0 jako wariant wyłącznie do porównania kosztów. Przy wymogu użycia rzeczywistych bramek można przebadać zmienioną wersję A2 z pojedynczą bramką sprzętową jako demonstrator, na osobnym etapie.
