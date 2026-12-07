# Wykrywanie otwartej strony — warianty — Claude

Wersja 0.1, 2026-12-07. Znaczniki: patrz `analysis.claude.md`. Żaden wariant nie był testowany fizycznie. Ceny części: `bill-of-materials.claude.md` (ze źródłami i datami); tutaj podaję koszt **5 kanałów detekcji** (bez MCU, PCB i montażu wspólnych dla wszystkich wariantów) oraz koszt dodatkowych operacji, które dany wariant wymusza.

## 1. Ograniczenie fizyczne wspólne dla wszystkich wariantów

Kartki leżą w stosie; z dołu (spod stosu) widać tylko najniższą kartkę. Czujnik może więc rozpoznać kartkę i tylko wtedy, gdy:

- patrzy przez **otwory** w kartkach leżących niżej (H — kodowanie „termometryczne”), albo
- patrzy na **fragment kartki i wystający poza obrys bloku**, nad którym nie ma innych kartek (T — języki indeksowe, kodowanie „tożsamościowe”), albo
- jest **w grzbiecie** i reaguje na obrót kartki (M1/M2/M3/M4 — wymaga precyzji przegubu), albo
- mierzy wielkość **analogową zależną od liczby kartek** (grubość stosu, pojemność, pole magnetyczne).

## 2. Lista wariantów

| ID | Nazwa | Zasada | Nowy? |
|---|---|---|---|
| **T-IR** | Języki indeksowe + odbiciowy IR | Każda kartka ma język nad panelem w osobnym slocie; pod nim para dioda IR + fototranzystor mierzy odbicie impulsowo (ON−OFF) | **nowy (Claude)** |
| **T-amb** | Języki indeksowe + pasywny fototranzystor | Jak wyżej, ale tylko cień języka przy świetle otoczenia; ta sama płytka co T-IR bez diod IR | **nowy (Claude)** |
| **H-amb** | Otwory + pasywne fototranzystory (README O1/O2) | Czujniki pod stosem, otwory w kartkach; odsłonięcie = światło | README |
| **H-IR** | Otwory + odbiciowy IR (README O3) | Czujnik pod stosem widzi przez otwory pierwszą pełną kartkę | README |
| **M1** | Języki izolujące w grzbiecie (README) | Języki rozsuwają blaszki sprężyste | README |
| **M2** | Mostek przewodzący (README) | Folia na języku zwiera pola | README |
| **M3/M4** | Tact / mikroprzełącznik z dźwignią (README) | Krzywka/dźwignia naciskana przez kartkę | README |
| **M5** | Pogo piny (README) | — | README |
| **C** | Pojemnościowy | Elektroda pod językiem, w języku warstwa przewodząca zalaminowana wewnątrz kartki | **nowy (Claude)** |
| **MAG** | Magnes w kartce + czujnik Halla / kontaktron | Pole magnesu kartki | **nowy (Claude), odrzucony** |
| **O4** | Jeden czujnik, otwory o różnej powierzchni (README) | — | README |

Wariant przekazany przez README jako hipoteza „aktywna bariera optyczna” jest w praktyce H-IR/T-IR; „specjalny ruchomy selektor” to dodatkowa część mechaniczna — nie rozwijam (więcej części, mniej niezawodności).

## 3. Opis wariantów

Koszty: **[SZACUNEK]** na podstawie cen z `bill-of-materials.claude.md`; „seria” = koszt części detekcji + różnica kosztu operacji względem wariantu bazowego. Pewność: W — wysoka, Ś — średnia, N — niska.

### T-IR — języki indeksowe + odbiciowy IR (rekomendowany do testu nr 1)

- **Zasada:** kartka i ma język 10–12 mm poza brzegiem w slocie y_i. W panelu pod slotem: dioda IR 940 nm i fototranzystor obok siebie, za wspólnym okienkiem, z przegrodą. MCU mierzy ADC przy IR wyłączonym i włączonym; różnica to odbicie od języka (0–10 mm) — brak języka = brak bliskiego odbicia. Każdy czujnik widzi tylko jedną kartkę → 5 niezależnych bitów, poprawny stan to sufiks.
- **Komponenty:** 5 × IR LED SMD, 5 × fototranzystor SMD (lub 5 × zintegrowany czujnik odbiciowy), 5 + 5 rezystorów, 1 tranzystor kluczujący IR. Brak części w kartkach.
- **Koszt prototypu:** moduł TCRT5000 z zestawu lub 2–3 surowe czujniki — patrz BOM §2.
- **Koszt serii:** patrz tabela §4. Wykrój języków: drukarnia (w cenie wykrojnika, jednorazowo).
- **Montaż:** łatwy — wszystko SMT na PCB; brak regulacji.
- **Energia:** impulsy IR ~5–10 mA na diodę, 50–100 µs, 10–20 Hz → średnio ~10–100 µA tylko w trybie aktywnym; 0 w uśpieniu.
- **Trwałość:** bez styku; ograniczona trwałością języków kartonowych (zginanie, rozwarstwienie). **[HIPOTEZA]**
- **Zalety:** działa w ciemności; tożsamość kartek (diagnostyka, wykrycie złego stanu); języki ułatwiają dziecku przewracanie i niosą ikonę funkcji; brak otworów w ilustracjach; czujniki w jednym rzędzie na krawędzi PCB.
- **Wady:** języki wystają (ochrona przy zamknięciu — `mechanics.claude.md` §2.1); emisja IR (niska, impulsowa — ocena zgodności); 5 kanałów ADC → MCU 14–20 nóżek.
- **Ryzyka:** nasycenie fototranzystora w słońcu; dłoń nad przewróconym slotem daje fałszywie niższą pozycję; czarny zadruk spodu języka słabo odbija IR (rozwiązanie: jasny spód języka w projekcie graficznym).
- **Weryfikacja:** E1.1, E1.2, E2.1–E2.6.
- **Pewność:** zasada fizyczna W; zachowanie w słońcu i z dłonią N.

### T-amb — języki indeksowe + pasywny fototranzystor

- **Zasada:** jak T-IR, bez diod IR; język rzuca cień na fototranzystor.
- **Komponenty:** 5 × fototranzystor + 5 rezystorów.
- **Montaż/energia/trwałość:** jak T-IR, energia prawie zero.
- **Zalety:** najtańszy wariant bezstykowy; ta sama płytka co T-IR (diody IR jako „nie montować”).
- **Wady:** **nie działa w ciemności / półmroku** (czytanie do snu!); język 0–10 mm nad okienkiem rzuca słaby cień przy świetle rozproszonym z boku.
- **Ryzyka:** wymaga adaptacji progów do światła; kontrast cienia może być za mały.
- **Weryfikacja:** E1.3.
- **Pewność:** Ś.

### H-amb — otwory + pasywne fototranzystory (README O1/O2)

- **Zasada:** czujniki pod stosem w tylnej tablicy, kartka j ma otwory nad czujnikami i < j. Czujnik i odsłonięty, gdy kartki 1..i przewrócone. Kodowanie termometryczne.
- **Komponenty:** 5 fototranzystorów (TEPT4400 lub SMD), rezystory; PCB pod tylną tablicą (otwory także w tylnej tablicy).
- **Zalety:** **[FAKT]** zasada stosowana w produkcie komercyjnym (Hacky Labs, strona „technical details” — `risks.claude.md`); najprostsza mechanika (otwory sztancowane); brak wystających części.
- **Wady:** nie działa w ciemności; palec w otworze = zasłonięty czujnik; otwory w ilustracjach; stos otworów musi się pokrywać ±1 mm mimo luzu grzbietu; brak tożsamości kartek.
- **Ryzyka:** podobieństwo do rozwiązania konkurenta; zgłoszenie Hallmark US20260011263A1 (w toku) dotyczy wyrównanych otworów nad czujnikiem światła, ale **wszystkie zastrzeżenia niezależne (1, 7, 18) wymagają folii na otworach** (sprawdzone 2026-12-07, zgodnie z recenzją Codexa) — wariant bez folii jest literalnie poza nimi; ocena ryzyka do FTO (`risks.claude.md` §3). Konkurent potrzebuje złożonej adaptacji do światła (śledzenie minimów/maksimów przez minuty — [Hacky Labs, technical details](https://hackylabs.com/pages/technical-details)).
- **Weryfikacja:** E1.3, E1.4.
- **Pewność:** zasada W, zachowanie w półmroku N.

### H-IR — otwory + odbiciowy IR (README O3)

- **Zasada:** czujnik pod stosem widzi przez otwory pierwszą pełną kartkę (odległość 0–8 mm) albo „nic” (przewrócona).
- **Wady względem T-IR:** odbicia od ścianek otworów (wiązka diody rozbiega się na 8 mm głębokości otworu), większe otwory, brak tożsamości kartek. Zalety względem T-IR: brak wystających języków.
- **Pewność:** Ś.

### M1 — języki izolujące w grzbiecie (koncepcja główna README)

- **Zasada:** README §6.1.
- **Komponenty:** 5 par blaszek sprężystych + pola kontaktowe, prowadnice, języki w kartkach.
- **Montaż:** trudny — ręczny montaż sprężyn i regulacja szczelin w kartonowym grzbiecie.
- **Energia:** ~0 (styki statyczne; sieć R impulsowo).
- **Trwałość:** ścieranie języków, utlenianie styków przy prądach µA.
- **Zalety:** pasywny, działa w ciemności, potencjalnie najtańsze części.
- **Wady i ryzyka:** `analysis.claude.md` §3 — kolizja geometrii z przegubem, odsłonięty metal, zużycie kartonu, robocizna.
- **Weryfikacja:** E1.5 (tylko niezawodność samego styku); pełna geometria dopiero gdyby E1.5 wypadł bardzo dobrze.
- **Pewność:** wada geometryczna Ś (analiza, nie test).

### M2 — mostek przewodzący

- Folia/taśma miedziana na języku zwiera dwa pola. **Wady:** metal na kartce (dostępny dla dziecka), klej odpada, folia się łamie, wymaga docisku. Kategorycznie niezgodne z zasadą „brak metalu w kartkach”. Tylko jako porównanie.

### M3/M4 — tact / mikroprzełącznik

- Kartka nie ma ciężaru wystarczającego do pewnego nacisku (kartka 150 × 150 mm z tektury 2 mm o gramaturze 1800 g/m² ([Netuno](https://netuno.pl/tektura-introligatorska-2-0mm-1260g-szara-70x100-1573.html)) waży ~40 g, ciężar ~0,4 N, na podporze przy krawędzi ≤ 0,2 N; B3F-1000 wymaga 0,98 ± 0,29 N ([karta Omron, archiwum](https://engineering.purdue.edu/ece477/Archive/2008/Spring/S08-Grp12/datasheets/B3F-1000.pdf))), a dziecko może ją podnieść. Wymaga krzywki w grzbiecie — ta sama niepewność geometrii co M1. Mikroprzełącznik: koszt ~1–2 PLN/kanał w serii i duży gabaryt. **Rola: wzorzec pomiarowy w module testowym.**

### M5 — pogo piny

- Drogie, boczne obciążenie, metal. Nie rozwijać.

### C — pojemnościowy

- **Zasada:** elektroda na PCB pod językiem; w języku zalaminowana (niewidoczna, niedostępna) warstwa przewodząca, np. folia aluminiowa między warstwami kartonu albo farba przewodząca pod zadrukiem. Pomiar pojemności wzajemnej dwóch elektrod mostkowanych warstwą.
- **Zalety:** brak optyki, działa w ciemności, brak IR.
- **Wady:** dłonie dziecka silnie zaburzają pomiar; wilgotność kartonu; niestandardowa operacja w drukarni (warstwa przewodząca); część MCU nie ma sprzętowego czujnika pojemnościowego (pomiar programowy możliwy).
- **Pewność:** N. Hipoteza na później, jeśli warianty optyczne zawiodą.

### MAG — magnes + Hall/kontaktron (odrzucony)

- Działa w ciemności i przez karton, czujnik Halla jest tani. **Odrzucam ze względu na priorytet 1**: magnes w kartonowej kartce gryzionej przez dziecko może się uwolnić; normy zabawek mają szczególne wymagania dla magnesów, a README słusznie zakłada ich unikanie. Do ewentualnego powrotu tylko dla wyrobu 3+ z magnesem w zamkniętej plastikowej obudowie — co przeczy idei kartek kartonowych.

### O4 — jeden czujnik, otwory różnej wielkości

- Zależność od kąta i światła, otwory w stosie wzajemnie się przesłaniają. Pewność, że zadziała powtarzalnie: N. Nie rozwijać.

## 4. Porównanie kosztów i parametrów (5 kanałów)

Koszt części detekcji wyliczony w `cost-estimation.claude.md` §3 (tabela wariantów) na podstawie cen ze źródłami; tu wynik zbiorczy.

Koszt części 5 kanałów w PLN netto (szczegóły i źródła: `cost-estimation.claude.md` §3, `bill-of-materials.claude.md` §3).

| Wariant | Prototyp | 100 szt. | 1000 szt. | 10 000 szt. | Montaż | Energia (tryb aktywny) | Trwałość | Pewność |
|---|---:|---:|---:|---:|---|---|---|---|
| **T-IR** | 7 | 2,01 | 1,63 | 1,28 | SMT, łatwy | ~10–100 µA (impulsy IR) | języki kartonowe | Ś |
| **T-amb** | 8,45 | 0,82 | 0,82 | 0,52 | SMT, łatwy | ~0 | języki kartonowe | Ś |
| **H-amb** | 8,45 | 0,82 | 0,82 | 0,52 | SMT, łatwy | ~0 | otwory | Ś |
| H-IR | 7 | 2,01 | 1,63 | 1,28 | SMT, łatwy | ~10–100 µA | otwory | Ś |
| M1 | 11 | ~3,8 | ~3,5 | ~2,5 | ręczny, trudny | ~0 | styki + karton | N |
| M2 | 20 | ~2,2 | ~2,0 | ~1,5 | ręczny | ~0 | folia | N |
| M4 | 0 | 12–18 | niezw. | niezw. | ręczny | ~0 | dobra (przełącznik) | N |
| M5 | — | 15–25 | — | — | ręczny | ~0 | — | N |
| MAG | — | 1,92 + magnesy | 1,34 + magnesy | 1,27 + magnesy | ręczny (magnesy) | 16 µA/czujnik ciągle (MH248) | dobra | Ś |
| C | ~0 | ~0 + drukarnia | ~0 + drukarnia | ~0 + drukarnia | niestandardowy w drukarni | mały | nieznana | N |

Wniosek: różnice cen części między wariantami optycznymi (≤ 1,2 PLN) są małe wobec kosztu bloku i montażu. O wyborze powinny zdecydować niezawodność i bezpieczeństwo, nie cena czujnika.

## 5. Ranking

Ranking ważony priorytetami użytkownika (1 = najważniejszy). Skala 1–5 (5 = najlepiej). Waga = 9 − numer priorytetu (bezpieczeństwo 8, koszt 7, niezawodność 6, prostota 5, energia 4, edukacja 3, estetyka 2, skalowanie 1). Oceny to **moje szacunki przed testami** — po etapie 1 zastąpić wynikami.

| Wariant | Bezp. (8) | Koszt (7) | Niezaw. (6) | Prostota (5) | Energia (4) | Eduk. (3) | Estet. (2) | Skal. (1) | **Suma** |
|---|---|---|---|---|---|---|---|---|---|
| **H-amb** | 5 | 5 | 2 | 5 | 5 | 3 | 3 | 5 | **152** |
| **T-IR** | 4 | 4 | 4 | 5 | 4 | 4 | 4 | 5 | **150** |
| **T-amb** | 4 | 5 | 2 | 5 | 5 | 4 | 4 | 5 | **149** |
| **H-IR** | 5 | 4 | 3 | 5 | 4 | 3 | 3 | 5 | **147** |
| C | 5 | 4 | 2 | 3 | 4 | 3 | 4 | 3 | 131 |
| MAG | 1 | 4 | 4 | 4 | 4 | 3 | 4 | 4 | 117 (wykluczony warunkiem bezpieczeństwa) |
| M3/M4 | 3 | 2 | 3 | 2 | 5 | 3 | 3 | 2 | 103 |
| M2 | 1 | 4 | 2 | 2 | 5 | 3 | 3 | 2 | 95 |
| M1 | 2 | 3 | 2 | 1 | 5 | 3 | 3 | 1 | 90 |
| M5 | 2 | 1 | 3 | 2 | 5 | 3 | 3 | 2 | 88 |

Sumy przeliczone skryptem (iloczyn ocen i wag). Uzasadnienie:

1. **Czterej optyczni finaliści mieszczą się w 5 punktach (147–152) — to remis w granicach błędu szacunków.** Kolejność rozstrzygną testy etapu 1, nie ta tabela.
2. **H-amb** wygrywa ceną, energią i bezpieczeństwem (brak IR). Przegrywa niezawodnością: w półmroku nie działa, a palec w otworze daje błędny odczyt. Dla książki czytanej dzieciom do snu to realna wada. Silny kandydat, jeśli zaakceptujemy wymaganie „działa przy oświetleniu ≥ X lx”.
3. **T-IR** — jedyny finalista łączący działanie w ciemności, brak styków i tożsamość kartek przy montażu wyłącznie SMT. Kosztuje ~1 PLN więcej za diody IR i wymaga ochrony wystających języków. **Moja rekomendacja do testu nr 1** razem z O5 Codexa (bariera IR w rynnie) — testy rozstrzygną niezawodność w ciemności i przy dłoni.
4. **T-amb** testujemy „za darmo” na płytce T-IR (bez diod IR). **H-IR** ma wady obu podejść: odbicia od ścianek otworów i ryzyko IP otworów.
5. Macierz nie zawiera kryterium własności intelektualnej. Po sprawdzeniu zastrzeżeń Hallmarka (wszystkie niezależne wymagają folii na otworach) **nie traktuję IP jako argumentu przeciw H-amb** — to sprawa do FTO, a nie różnica w rankingu.
6. Warianty stykowe (M1–M5) przegrywają przede wszystkim bezpieczeństwem (metal, styki dostępne dla dziecka) i prostotą montażu, a nie ceną części.

Różnica między T-IR a H-amb jest mała i oparta na szacunkach, dlatego **etap 1 testuje oba** (jedna kaseta K1/K2 + przystawka otworowa z `mechanics.claude.md` §5).
