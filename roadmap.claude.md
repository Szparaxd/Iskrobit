# Roadmapa — Claude

Wersja 0.1, 2026-12-07. Każdy etap kończy się bramką decyzyjną użytkownika. Nie zamawiam komponentów ani produkcji. Czasy to **[SZACUNEK]** przy pracy po godzinach jednej osoby.

| Etap | Zakres | Wynik | Bramka (kto decyduje) | Czas |
|---|---|---|---|---|
| **0. Analiza i inwentarz** | Ta dokumentacja; spis części; Faza 2 (recenzja krzyżowa) po zgodzie użytkownika | Inwentarz, lista braków, decyzje D-01…D-04 | Użytkownik: wiek docelowy, kanał sprzedaży, priorytet wariantów do testu | 1 tydz. |
| **1. Pojedyncza kartka** | Model OpenSCAD modułu testowego, szkic Arduino (CSV, impulsowy IR, ADC), testy E1.1–E1.8 | Raport porównawczy, 2 finaliści | Użytkownik: wybór 2 wariantów | 2–3 tydz. |
| **2. Sześć pozycji** | Ręczny blok 5 kartek, płytka stykowa/uniwersalna z 5 kanałami, firmware z dekodowaniem i filtrem, testy E2.x | Jeden wariant detekcji z danymi | Użytkownik: wybór detekcji (ADR) | 3–4 tydz. |
| **3. Elektronika docelowa** | Wybór MCU (zakup kilku płytek deweloperskich za kilkanaście PLN), firmware produkcyjny z testami logiki na PC, schemat i PCB w KiCadzie, 5 szt. PCB z montażem SMT | Działający prototyp inżynierski + pomiary prądu | Użytkownik: MCU, zasilanie, PCB | 4–6 tydz. |
| **4. Prototyp produktu** | Treść i ilustracje autorskie, prototyp drukarski bloku z językami, kaseta modułu (druk 3D), wstępna ocena ryzyka | 3–5 egzemplarzy pokazowych (dla dorosłych) | Użytkownik: RFQ do drukarni i laboratorium | 6–10 tydz. |
| **5. Weryfikacja rynku i zgodności** | Badanie nazwy (UPRP/EUIPO), FTO u rzecznika, oferta laboratorium, RFQ drukarni (PL i producent książek dźwiękowych), rozmowy z rodzicami/sklepami | Pełny model kosztów, decyzja go/no-go | Użytkownik | równolegle z 3–4 |
| **6. Seria pilotażowa** | 100–300 szt., badania, dokumentacja techniczna, deklaracja zgodności | Produkt dopuszczony do sprzedaży | Użytkownik | po badaniach |

## Najbliższe kroki (kolejność)

1. Decyzje D-01 (wiek), D-02 (kanał), D-03 (warianty do etapu 1) — `decisions.claude.md`.
2. Inwentaryzacja fizyczna wg `bill-of-materials.claude.md` §1.
3. Zakup tylko brakujących części z listy „etap 1” (~40–70 PLN, `bill-of-materials.claude.md` §2) — po akceptacji użytkownika.
4. Ja: model modułu testowego (`mechanical/test-module.claude.scad`) i szkic `firmware/arduino-test/page-sensor-test.claude.ino` z formatem CSV.
5. Faza 2: recenzja dokumentacji Codexa po zgodzie użytkownika.

## Ścieżka krytyczna i ryzyka harmonogramu

- Najdłuższy element poza moim wpływem: badania zgodności i odpowiedzi drukarni. Warto wysłać zapytania ofertowe wcześnie (etap 4), z rysunkiem bloku z językami.
- Etap 2 może wykazać, że żaden wariant nie spełnia kryteriów w ciemności — wtedy wracamy do decyzji, czy dopuszczamy wariant aktywny IR (wyższy koszt) albo zmieniamy wymaganie (np. „działa przy oświetleniu ≥ 20 lx”).
