# Konstrukcja mechaniczna — Claude

Wersja 0.1, 2026-12-07. Znaczniki: patrz `analysis.claude.md`. Nic z poniższego nie zostało wykonane ani zmierzone. Wszystkie wymiary to **[ZAŁOŻENIE]** do pomiaru.

## 1. Zasada nadrzędna

Kartki mają nieść wyłącznie **kształt** (wykrój drukarni). Cała elektronika, łącznie z czujnikami, ma być na jednej płytce w nieruchomej części książki. Nie ma przewodów, folii ani metalu w kartkach. Dzięki temu:

- drukarnia produkuje standardowy blok kartonowy z dodatkowym wykrojem (operacja, którą już wykonuje),
- montaż końcowy to: wklejenie/zaciśnięcie bloku + włożenie płytki + zamknięcie pokrywy,
- nie ma części, które dziecko może oderwać od kartki.

## 2. Układ produktu (propozycja, wariant T-IR)

```text
   widok z góry, książka otwarta na pozycji p (nie w skali)

   +----------------+----------------+---+----------+
   |                |                |T1 |          |
   |  lewy stos     |  prawy stos    |---|  [ A ]   |
   |  (kartki       |  (kartka p     |T2 |          |
   |   1..p-1)      |   na wierzchu) |---|   (LED)  |
   |                |                |T3 |          |
   |                |                |---|  [ B ]   |
   |                |                |T4 |          |
   |                |                |---|          |
   |                |                |T5 |          |
   +----------------+----------------+---+----------+
     okładka przednia   tylna tablica   strefa   panel
                        bloku           języków  przycisków
                                        ~12 mm   ~30 mm
```

- **Blok:** okładka przednia + 5 przewracanych kartek + tylna tablica (wewnętrzna strona tylnej okładki to prawa strona pozycji 6). Pozycja p pokazuje po prawej przód kartki p (p = 1..5) albo tylną tablicę (p = 6).
- **Języki indeksowe:** kartka i ma język wysunięty o ~10–12 mm poza brzeg, na własnej wysokości y_i (5 slotów po ~22 mm na 150 mm wysokości, odstępy ~6 mm). **[ZAŁOŻENIE]**
- **Strefa języków:** pod językami, w panelu, okienka czujników — po jednym na slot. Czujnik i widzi tylko język kartki i, bo żadna inna kartka nie sięga w ten obszar.
- **Panel przycisków:** A, B i LED. Duże przyciski (Ø ≥ 25 mm nakładki) dostępne w każdej pozycji.
- **Wymiar całości:** ~150 × 195 mm przy panelu 45 mm (12 strefa + 30 przyciski + rant).

Wysokość języka kartki i nad panelem jest stała (nie zależy od tego, które kartki są przewrócone, bo leżą pod nią tylko kartki i+1..5): h_i ≈ (5 − i)·t + h0, gdzie t ≈ 1,5–2 mm, h0 = luz konstrukcyjny. Dla t = 2 mm: 0–8 mm + h0. **[FAKT geometryczny przy założeniu płasko leżącego stosu]**

### 2.1. Ochrona języków i przycisków przy zamkniętej książce

Języki wystają poza blok, więc wymagają ochrony. Opcje **[DO DECYZJI D-10, po próbach]**:

1. **Okładka przednia poszerzona do pełnej szerokości (~195 mm)** — po zamknięciu przykrywa języki i panel; przyciski nie wciskają się w torbie. Po otwarciu okładka leży po lewej, szersza od kartek (element graficzny). Mój faworyt.
2. Rant obudowy wyższy od stosu języków — języki w „kieszeni”.
3. Języki w obrysie bloku (wycięcia zamiast występów) — wymaga innej geometrii czujników; mniej odporne na światło.

### 2.2. Połączenie bloku z częścią elektroniczną

| Wariant | Prototyp | 100 szt. | 1000+ szt. | Uwagi |
|---|---|---|---|---|
| A. Obudowa drukowana 3D (P1S), blok wklejony | tak | możliwe (czas druku) | nie | Tylko PLA/PETG, bez założenia zgodności materiału |
| B. Kieszeń w pogrubionej tylnej okładce (kaszerowane warstwy z wykrojem), moduł elektroniczny w plastikowej kasecie wklejonej w kieszeń | ręcznie | tak | tak | **Technologia znana z książek dźwiękowych** („sound books”): moduł z przyciskami, LED i koszykiem baterii osadzony w okładce. Najbardziej skalowalny kierunek. **[HIPOTEZA: dostępność dostawcy do RFQ]** |
| C. Obudowa wtryskowa | nie | nie | ≥10 000 | Forma wtryskowa to koszt rzędu dziesiątek tys. PLN **[SZACUNEK, niska pewność]** |

**Rekomendacja:** prototypy w wariancie A, projekt od początku pod wariant B (płaska kaseta modułu ~45 × 150 × 12 mm z koszykiem 2–3 × AAA i pokrywą na wkręt).

## 3. Grzbiet i blok

- Blok standardowej książki kartonowej od drukarni (kaszerowanie, sztancowanie, zaokrąglone rogi, języki indeksowe w wykroju). Języki indeksowe w książkach kartonowych to znana oferta drukarni („tabbed board book”) — potwierdzenie u konkretnych drukarni w `cost-estimation.claude.md`.
- Ręczny prototyp jak w README §4.1 (tektura introligatorska + płótno), ale z językami przy brzegu zamiast przy grzbiecie. Nie zależy nam na precyzji przegubu — czujnik nie wymaga precyzyjnej osi, bo język tylko „jest” albo „nie ma go” nad okienkiem, z tolerancją ±3–4 mm w poziomie.
- Spostrzeżenie: sklejanie dwóch tektur 2 mm plecami daje ~4,2 mm na kartkę (README §4.1 słusznie ostrzega). W ręcznym prototypie użyć tektury 1 mm ×2 → ~2,2 mm.

## 4. Przyciski, LED, bateria

- **Przyciski:** tact switch 12 × 12 mm z dużą nakładką albo membrana pod zadrukowaną nakładką (jak w książkach dźwiękowych). Siła nacisku ~1,5–2,5 N jest odpowiednia dla dziecka **[ZAŁOŻENIE do testu ergonomii]**. Nakładki nie mogą dać się wyjąć (mała część).
- **LED:** jedna dioda za rozpraszającym okienkiem Ø 10–15 mm (lepiej widoczna niż goła 5 mm, brak wystającej soczewki).
- **Bateria:** koszyk 2 × AAA lub 3 × AAA zintegrowany z kasetą, pokrywa na wkręt (wymóg do potwierdzenia w normach — `risks.claude.md`). Bez wyłącznika; auto-uśpienie (patrz `electronics.claude.md`). **[DO DECYZJI D-05]**

## 5. Moduł testowy: wykrycie przewrócenia jednej kartki

Cel: porównać metody detekcji na **jednej kartce**, bez budowy książki, z możliwością symulowania wysokości kartki 1..5 w stosie. Konstrukcja ma być odwracalna i regulowana.

```text
   przekrój (nie w skali)

                kartka testowa (tektura 2 mm, język 12 mm)
                 ________________________________
   zawias z  -> |________________________________|=====język=====
   taśmy        ^                                       |  h (0..12 mm)
   na bloku     stos dystansowy (0..4 tektury)          v
   ==============================================  [okienko czujnika]
   płyta bazowa (druk 3D)                      [ kaseta czujnika ]  <- wymienna
                                               [ podkładki h      ]
```

Elementy:

1. **Płyta bazowa** (druk 3D, ~200 × 120 mm) z gniazdem na wymienną kasetę czujnika i miejscem na dystansowe tektury.
2. **Kartka testowa** z językiem, przyklejona taśmą płócienną do bloczka — przewracana ręcznie lub przez prosty serwo-przewracacz (opcjonalnie, do testów 1000+ cykli).
3. **Podkładki wysokości** (druk 3D, 0, 2, 4, 6, 8, 10, 12 mm) — symulacja pozycji kartki w stosie.
4. **Kasety czujników** (każda to mały wydruk z gniazdem):
   - K1: odbiciowy IR (moduł TCRT5000 z zestawu lub surowy czujnik), sterowanie diodą IR z GPIO przez tranzystor,
   - K2: fototranzystor/fotorezystor otoczenia (pasywny),
   - K3: para sprężystych blaszek z wkładanym językiem (M1 — sama niezawodność styku, bez geometrii grzbietu),
   - K4: mikroprzełącznik z dźwignią z zestawu (wzorzec mechaniczny),
   - K5 (później): elektroda pojemnościowa.
5. **Przystawka otworowa** — 4 tektury z otworami Ø 6/8/10 mm nad kasetą K1/K2, do porównania z wariantem otworowym (H-amb / H-IR).
6. **Osłona światła** — czarny kartonowy „namiot” do testów w ciemności i lampa o regulowanej jasności.

Parametry do zapisania w modelu (OpenSCAD, parametry jako zmienne, **nie** jako sprawdzone wymiary): grubość kartki, długość i szerokość języka, wysokość h, średnica okienka, odległość czujnik–okienko, luz kasety 0,2–0,3 mm/stronę.

Model OpenSCAD i szkic Arduino przygotuję w kolejnym kroku, po akceptacji koncepcji (`roadmap.claude.md`, etap 1).
