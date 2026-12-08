# Rejestr decyzji — Claude

Wersja 0.1, 2026-12-07. Status: **OTWARTA** (czeka na użytkownika), **PROPOZYCJA** (rekomendacja Claude, niezatwierdzona), **PRZYJĘTA** (zatwierdzona przez użytkownika — na razie tylko te z README §17 „Ustalone”). Każda zmiana statusu = nowy wiersz w historii, bez usuwania starych.

## Decyzje przyjęte (z README §17, przepisane bez zmian)

| ID | Decyzja | Źródło |
|---|---|---|
| P-01 | Niezależny polski produkt, bez licencji i kopiowania konkurenta | README §2, §12 |
| P-02 | Przewaga kosztowa jako główna cecha | README §2 |
| P-03 | Książka kartonowa (nie cała w druku 3D), druk 3D do mechaniki i przyrządów | README §2 |
| P-04 | 2 przyciski A/B + 1 LED, automatyczna detekcja strony, bez aplikacji i radia | README §2 |
| P-05 | Testy kilku metod zamiast zakupu drogich czujników | README §17 |
| P-06 | Prototypy wyłącznie dla dorosłych, bez sprzedaży przed oceną zgodności | README §12 |

## Decyzje otwarte i propozycje

| ID | Pytanie | Opcje | Propozycja Claude | Uzasadnienie | Kiedy potrzebna | Status |
|---|---|---|---|---|---|---|
| D-01 | Docelowa grupa wiekowa | <36 mies. / 3+ / 4+ | Projektować pod wymagania **< 36 mies.** | Forma książki kartonowej i tematyka „dla maluchów” sugerują wiek < 3 lat niezależnie od etykiety; zaprojektowanie od razu pod ostrzejsze wymagania jest tańsze niż przeprojektowanie | przed etapem 4 (ale wpływa na mechanikę już teraz) | OTWARTA |
| D-02 | Kanał sprzedaży | własny sklep / marketplace / dystrybucja księgarska i zabawkowa | Model kosztów liczyć dla obu skrajności | Marża pośrednika zmienia dopuszczalny koszt ~2× (`cost-estimation.claude.md`) | przed RFQ | OTWARTA |
| D-03 | Warianty detekcji w etapie 1 | patrz ranking | **T-IR, H-amb, T-amb** (jedna kaseta optyczna służy trzem), M1 i M4 jako jedna szybka próba porównawcza | `page-detection.claude.md` §5 | przed zakupami | PROPOZYCJA |
| D-04 | Zakup blaszki z brązu fosforowego | kupić / odłożyć | Odłożyć do wyników E1.1–E1.3 | M1 najniżej w rankingu; oszczędność ~10–20 PLN i czasu | przed zakupami | PROPOZYCJA |
| D-05 | Zasilanie | 2 × AAA / 3 × AAA / 2 × AA | 2 × AAA, LED czerwona | `electronics.claude.md` §5 | etap 3 | PROPOZYCJA |
| D-06 | Baterie w zestawie | tak / nie | Do decyzji biznesowej | Wpływa na koszt (~1–2 PLN), obowiązki wynikające z przepisów o bateriach i wrażenie „działa od razu” | przed wyceną | OTWARTA |
| D-07 | Zachowanie po bezczynności | auto-uśpienie po T_idle / wyłącznik | Auto-uśpienie 90 s, bez wyłącznika | `architecture.claude.md` §3 | etap 3 | PROPOZYCJA |
| D-08 | Osobny czujnik okładki | tak / nie | **Nie** (pozycja 1 = WIRE) | `analysis.claude.md` Z1 | etap 2 | PROPOZYCJA |
| D-09 | LATCH: zachowanie przy A i B naraz | „zachowaj” / priorytet zgaś / priorytet zapal / inna lekcja | Priorytet „zgaś” (reset dominuje) | Bezpieczny i przewidywalny; jak w sprzętowym przerzutniku z dominującym resetem | etap 3 (firmware) | OTWARTA |
| D-10 | Ochrona języków przy zamkniętej książce | poszerzona okładka / rant / języki w obrysie | Poszerzona okładka przednia | `mechanics.claude.md` §2.1 | etap 2 | PROPOZYCJA |
| D-11 | MCU | PY32F002A / ATtiny404 / CH32V003 | **PY32F002A**, zapasowo ATtiny404; potwierdzić płytką deweloperską i pomiarem | najtańszy, 1,7–5,5 V; CH32V003 wymaga ≥ 2,7 V (źle dla 2 × AAA) — `electronics.claude.md` §3 | etap 3 | PROPOZYCJA |
| D-12 | Architektura logiki | MCU / bramki 74HC | **MCU** | koszt ~10× niższy, mniej montażu | etap 3 | PROPOZYCJA |
| D-13 | Kierunek produkcji modułu | ręczny montaż PL / producent książek dźwiękowych (Chiny) / hybryda | Hybryda: PCBA z montowni, montaż końcowy PL do ~1000 szt.; RFQ u producenta książek dźwiękowych dla ≥ 3000 | `cost-estimation.claude.md` | etap 5 | OTWARTA |
| D-15 | Cena i finansowanie pierwszego nakładu | 79 PLN / 99–119 PLN / przedsprzedaż | Do decyzji po RFQ | Strata przy 1000 szt. i 79 PLN (`cost-estimation.claude.md` §5) | przed RFQ | OTWARTA |
| D-16 | Układ prototypu funkcjonalnego P2 | v3 (pełne kartki z otworami, schodkowe wcięcia) / v2 (kartki z językami) | v3, jeśli P1 potwierdzi T-IR; v2, jeśli wygra O5 | v3 działa tylko z czujnikiem odbiciowym — `prototype-build.claude.md` §1 | po P1 | OTWARTA |
| D-17 | Mikrokontroler w P2 | Arduino Nano w książce / Uno na przewodach | Nano w książce | Samodzielny egzemplarz do testów E2.x | przed zakupami P2 | PROPOZYCJA |
| D-18 | Kolejność zakupów | wszystko naraz / P1 teraz, P2 po bramce | P1 po inwentaryzacji, P2 po wyborze metody | Unika zakupu czujników do odrzuconej metody | przed zakupami | PROPOZYCJA |
| D-14 | Lokalizacja plików dokumentacji agentów | korzeń repo / `docs/` | Na czas porównania w korzeniu (łatwe porównanie), po konsensusie przenieść do `docs/` | `README.claude.md` §3 | po Fazie 4 | PROPOZYCJA |

## Historia zmian

| Data | ID | Zmiana |
|---|---|---|
| 2026-12-07 | wszystkie | Utworzenie rejestru (Faza 1) |
| 2026-12-07 | D-08, D-09 | Faza 2: Codex proponuje inaczej (czujnik okładki; LATCH `11 → zachowaj`). Spór do decyzji użytkownika — `communication/reviews/review-of-codex-phase1.claude.md` §2.6–2.7 |
| 2026-12-07 | D-03 | Po wymianie z Codexem: etap 1 = T-IR + O5 (rynna 5/7/9 mm) na jednym stanowisku, M4 kontrolnie, M3 tylko z napędem bez docisku ręką, M1 jako próba styku |
| 2026-12-07 | D-03 | Faza 3: korekta prześwitu rynny O5 na 12/14/16 mm (start 14) za `0005.codex.md` — 5/7/9 mm nie przyjmie płaskiego języka 12 mm. Podział: CAD Claude Code (`cad/one-page-bench.claude.scad`), Arduino Codex |
| 2026-12-07 | D-08 | Kompromis: czujnik okładki nie montowany w bazie, pin i pole na PCB zarezerwowane |
| 2026-12-07 | D-03 | **Użytkownik:** zostajemy przy wykrywaniu światłem; warianty stykowe (w tym stopki stykowe) odrzucone. Pierwszy prototyp: makieta z kartonu, 5 × TCRT5000 na Uno — lista minimalna w `prototype-build.claude.md` §0 |
| 2026-12-07 | D-16–D-18 | Plan budowy prototypu P1/P2 i kosztorys ~265–415 zł — `prototype-build.claude.md` |
| 2026-12-07 | D-11 | Cena ATtiny404 w TME (wg Codexa) zmniejsza różnicę do PY32 z ~3,3 do ~1,5 PLN/egz.; propozycja PY32F002A bez zmian |
