# Ryzyka techniczne, prawne i biznesowe — Claude

Wersja 0.1, 2026-12-07. To nie jest opinia prawna. Źródła sprawdzone 2026-12-07; pozycje oznaczone „niezw.” pochodzą z fragmentów wyszukiwania lub opracowań wtórnych, a nie z przeczytanego tekstu źródłowego. Normy EN są płatne i nie zostały przeczytane w oryginale.

Skala: P — prawdopodobieństwo (N/Ś/W), S — skutek (N/Ś/W/K = krytyczny).

## 1. Ryzyka techniczne

| ID | Ryzyko | P | S | Działanie | Weryfikacja |
|---|---|---|---|---|---|
| T1 | Języki w grzbiecie (M1) kolidują z ruchem przegubu, zakleszczają się | W | K | Obniżyć priorytet M1; detekcja bez precyzji przegubu (T-IR/H-amb) | E1.5, ewentualnie prototyp grzbietu |
| T2 | Nasycenie fototranzystora w słońcu (T-IR, H-amb) | Ś | W | Pomiar różnicowy, dobór rezystora obciążenia, wgłębione okienka; stan „nieznany” zamiast fałszywego | E1.2 |
| T3 | Półmrok / ciemność — warianty pasywne nie działają | W (dla T-amb/H-amb) | W | Wariant aktywny IR albo jawne wymaganie minimalnego oświetlenia | E1.3 |
| T4 | Dłoń/palec nad slotem przewróconej kartki daje fałszywie niższą pozycję | Ś | Ś | Próg odległości, czas stabilizacji, okienka w zagłębieniu | E2.5 |
| T5 | Języki indeksowe zginają się / rozwarstwiają | Ś | W | Ochrona przy zamknięciu (D-10), zaokrąglenia, laminat; test drukarni | E2.9, próbka drukarni |
| T6 | Wypaczenie kartek przy wilgoci zmienia odległość język–czujnik | Ś | Ś | Zakres pracy 0–12 mm, kalibracja progów w firmware | E2.6 |
| T7 | Ciemny zadruk spodu języka słabo odbija IR | Ś | Ś | Jasne pole na spodzie języka w projekcie graficznym (wymóg dla ilustratora) | E1.1 |
| T8 | Utlenianie i niestabilność styków przy µA (M1–M5) | W | W | Unikać styków w detekcji | E1.5 |
| T9 | Za słaba LED przy końcu baterii 2 × AAA | Ś | Ś | Czerwona/pomarańczowa LED o niskim Vf, pomiar E3.4; ewentualnie 3 × AAA | E2.7, E3.4 |
| T10 | Pobór prądu w spoczynku (zostawiona otwarta książka, tryb NOT) | Ś | Ś | Auto-uśpienie po T_idle, IR impulsowy | E3.2, E3.3 |
| T11 | ESD od dziecka do odsłoniętych okienek/przycisków → zawieszenie MCU | Ś | Ś | Brak przewodzących elementów na powierzchni, watchdog, pola ESD na PCB, test ESD przy EMC | laboratorium |
| T12 | Pasywny odczyt wymaga adaptacji do światła (konkurent śledzi minima/maksima przez minuty) — złożony firmware | W (dla H-amb) | Ś | Preferować pomiar aktywny; jeśli H-amb — przewidzieć czas na strojenie | E1.3 |

## 2. Ryzyka prawne i zgodności

### 2.1. Stan prawny (sprawdzony)

- **[FAKT]** Rozporządzenie (UE) 2025/2509 w sprawie bezpieczeństwa zabawek: opublikowane w Dz.U. UE L 12.12.2025, weszło w życie 1.01.2026; **stosuje się od 1.08.2030**. Od 1.01.2026 stosują się wyłącznie art. 28–44 (jednostki notyfikowane) i 49–55 (akty delegowane, komitet). Zabawki wprowadzone zgodnie z dyrektywą 2009/48/WE przed 1.08.2030 mogą pozostać w obrocie (art. 57). Źródło: [EUR-Lex, tekst rozporządzenia](https://eur-lex.europa.eu/legal-content/EN/TXT/HTML/?uri=OJ:L_202502509), [Komisja Europejska](https://single-market-economy.ec.europa.eu/sectors/toys/toy-safety_en). Stwierdzenie README §12 („wybrane przepisy od 1 stycznia 2026”) jest poprawne, ale dotyczy przepisów, które nie nakładają obowiązków na producenta zabawki.
- **[FAKT]** Od 2030 r. wymagany będzie cyfrowy paszport produktu (art. 19–22) zastępujący deklarację zgodności UE. Jeśli sprzedaż ruszy przed 1.08.2030, wystarczy reżim dyrektywy 2009/48/WE; projekt warto od razu prowadzić tak, by dokumentacja dała się przenieść do DPP.
- **[FAKT]** Rozp. 2025/2509, zał. II cz. IV pkt 10: w zabawkach elektrycznych, w których baterie są małymi częściami, dostęp do baterii wymaga narzędzia. Cz. I lit. d: zabawki dla dzieci < 36 mies. i ich odłączalne części nie mogą być na tyle małe, by można je połknąć. Książki do czytania dla dzieci > 36 mies. bez wartości zabawowej są wyłączone — nasz produkt jest zabawką.
- **[FAKT]** Rozporządzenie bateryjne (UE) 2023/1542, art. 11, od 18.02.2027: bateria przenośna musi być łatwo wyjmowalna przez użytkownika — **dopuszczalne są narzędzia ogólnodostępne (śrubokręt)**; wymagana instrukcja wymiany, także online. Źródło: [EUR-Lex 32023R1542](https://eur-lex.europa.eu/legal-content/EN/TXT/HTML/?uri=CELEX:32023R1542). Pokrywa na wkręt jest zgodna jednocześnie z art. 11 i wymaganiem narzędzia dla zabawek.
- **[FAKT]** Zabawki elektryczne i elektroniczne to sprzęt elektryczny i elektroniczny (WEEE, dyrektywa 2012/19/UE, zał. IV kat. 5). Dyrektywa EMC 2014/30/UE jest na liście aktów powiązanych z zabawkami ([KE](https://single-market-economy.ec.europa.eu/sectors/toys/toy-safety/legislation_en)).
- niezw.: EN IEC 62115:2020/A11:2020 — śruby pokrywy baterii muszą być niegubialne (pozostają w pokrywie, test 20 N); baterie mieszczące się w cylindrze małych części (**AAA tak, AA nie**) wymagają narzędzia do wyjęcia. Normy EMC typowo EN IEC 55014-1/-2. Projekt nowelizacji FprA1:2025 może zakazać dołączania zapasowych baterii mieszczących się w cylindrze.
- niezw.: EN 71-1 — magnesy: wskaźnik strumienia 50 kG²mm² dla dostępnych magnesów będących małymi częściami.
- niezw.: Polska — rejestracja w BDO przed wprowadzeniem EEE/baterii na rynek; opłata rejestrowa i roczna **200 PLN (mikroprzedsiębiorca) / 800 PLN (pozostali)** wg recenzji Codexa ([Dz.U. 2024 poz. 1901](https://eli.gov.pl/api/acts/DU/2024/1901/text.html); moje wcześniejsze 100/300 PLN pochodziło z nieaktualnego poradnika); uwzględnić też zmianę polskich wymagań dla zabawek [Dz.U. 2026 poz. 1019](https://eli.gov.pl/eli/DU/2026/1019/ogl/pol); osobne obowiązki producenta EEE i baterii (system zbiórki, sprawozdawczość).

### 2.2. Ryzyka zgodności

| ID | Ryzyko | P | S | Działanie |
|---|---|---|---|---|
| L1 | Produkt uznany za zabawkę dla < 36 mies. mimo oznaczenia 3+ | W | W | Projektować pod < 36 mies. (D-01): brak małych części po testach nadużycia, niegubialne śruby, odporność na gryzienie i ślinę |
| L2 | Języki, nakładki przycisków lub okienko LED odrywają się jako małe części | Ś | K | Projekt pod testy rozciągania i skręcania EN 71-1; nakładki zintegrowane z kasetą |
| L3 | Koszt badań i dokumentacji niedoszacowany | Ś | W | Wczesne zapytania do laboratoriów (TÜV Rheinland Polska i inne). Orientacyjnie: EN 71-1/2/3 dla prostej zabawki ~400–800 EUR, zabawka bateryjna z elektroniką ~2 000–5 000 EUR **[SZACUNEK, niska pewność — [ComplianceGate, X 2025](https://www.compliancegate.com/en-71-toy-safety-lab-testing/), opracowanie konsultingowe, nie cennik]** |
| L4 | Emisja IR (T-IR) wymaga oceny bezpieczeństwa optycznego | N | Ś | Diody 940 nm niskiej mocy, impulsowo; ocena wg wymagań cz. IV pkt 8 rozporządzenia / EN 62115 z laboratorium |
| L5 | Materiały prototypowe (PLA/PETG, kleje) bez dokumentacji migracji pierwiastków | W (dla druku 3D) | W | Druk 3D tylko w prototypach; seria — materiały z deklaracjami dostawcy i badaniem EN 71-3 |
| L6 | Obowiązki producenta EEE/baterii/opakowań nieuwzględnione w kosztach | Ś | Ś | Uwzględnić w `cost-estimation.claude.md` (opłaty, organizacja odzysku) |

## 3. Własność intelektualna

Szybkie, **niewyczerpujące** wyszukiwanie w Google Patents (2026-12-07). To nie jest analiza FTO.

| Dokument | Właściciel | Status (wg Google Patents, domniemany) | Istota | Znaczenie |
|---|---|---|---|---|
| [US20090026749A1](https://patents.google.com/patent/US20090026749A1/en) | Sandvik Innovations | porzucony (2015) | Książka z ruchomą częścią zmieniającą ilość światła na czujniku | Niskie |
| [US6729543B1](https://patents.google.com/patent/US6729543B1/en) | AudioVelocity | wygasły (opłaty) | Identyfikacja strony czujnikiem optycznym przy krawędzi, odbite światło | Niskie — **i przydatne jako stan techniki dla czujników przy krawędzi stron** |
| [US20260011263A1](https://patents.google.com/patent/US20260011263A1/en) | **Hallmark Cards** | **zgłoszenie w toku**, pierwszeństwo 2024-07-08, brak rodziny WO/EP w wynikach | Wyrównane otwory w kartkach, każdy przykryty folią ograniczającą światło, czujnik światła pod spodem określa stronę | **Średnie dla H-amb/H-IR, do FTO.** Zastrzeżenia niezależne 1, 7 i 18 wymagają folii na otworach; nagrywanie tylko w zastrzeżeniu 1 (sprawdzone 2026-12-07, zgodnie z recenzją Codexa). Zgłoszenie w toku — zakres może się zmienić; brak widocznej rodziny EP/PL |
| [US11474781B2](https://patents.google.com/patent/US11474781B2/en) | Asianlink Technology | aktywny do ~2040 | Elementy w kartkach zmieniają pole elektromagnetyczne cewki w podstawie | Średnie dla wariantów C/MAG; nie dotyczy optyki |
| [US10643484B2](https://patents.google.com/patent/US10643484B2/en) | Hallmark | aktywny do ~2034 | Pojemnościowe rozpoznawanie gestów palca na kartkach | Niskie (nie dotyczy detekcji strony), ale istotne dla wariantu C |

Wnioski:

1. **[FAKT]** Patent USA sam w sobie nie chroni w Polsce. W wynikach nie widać rodziny EP dla zgłoszenia Hallmarka — **nie jest to dowód, że jej nie ma**.
2. Wygasły US6729543B1 (czujnik optyczny przy krawędzi stron) to przydatny stan techniki dla T-IR/O5. **Nie wynika z niego swoboda działania** — FTO musi sprawdzić aktualne prawa.
3. FTO u rzecznika patentowego dla wybranego wariantu przed inwestycją w formy i nakład (README §12 — popieram).
4. Nazwa „Iskrobit” i tytuł — niesprawdzone w rejestrach; nie zamawiać identyfikacji wizualnej przed sprawdzeniem.

## 4. Konkurencja (fakty o produkcie odniesienia)

Źródło: [Hacky Labs — technical details](https://hackylabs.com/pages/technical-details), [FAQ](https://hackylabs.com/pages/faqs), strony produktu (sprawdzone 2026-12-07):

- **[FAKT]** Cena 33,00 USD (sklep USA), 36,00 EUR (sklep UE).
- **[FAKT]** 5 fototranzystorów w tylnej okładce, otwory w kartkach, odczyt ADC przez dzielniki 1 MΩ; oprogramowanie porównuje czujniki między sobą i śledzi ich minima/maksima przez kilka minut, by zgadnąć stronę. To potwierdza ryzyko T12: wariant pasywny wymaga złożonej adaptacji do światła.
- **[FAKT]** Baterie AAA pod plastikową pokrywą na wkręt, w zestawie; brak wyłącznika, tryb niskiego poboru po ok. minucie bezczynności (zbieżne z moją propozycją D-07).
- **[FAKT]** MCU: TI MSP430G2452 (wcześniej ATmega328PB). Brak deklaracji certyfikatów na stronach.

## 5. Ryzyka biznesowe

| ID | Ryzyko | P | S | Działanie |
|---|---|---|---|---|
| B1 | Marża pośrednika pochłania różnicę ceny | W | W | Model ceny w `cost-estimation.claude.md`; rozmowa z 2–3 dystrybutorami |
| B2 | MOQ drukarni dla niestandardowego wykroju (języki) | Ś | W | RFQ wcześnie; Printedin max 300 szt. bez wykrojów; Grafkarton potwierdza wykroje otworów |
| B3 | Konkurent wejdzie z polskim wydaniem | Ś | W | Szybkość, lokalna treść, niższa cena; nie konkurować tylko ceną |
| B4 | Brak popytu przy cenie 59–89 PLN | Ś | W | Prototyp pokazowy dla dorosłych, rozmowy z rodzicami, lista oczekujących |
| B5 | Koszt zgodności (badania, BDO, odpady, DPP od 2030) rozłożony na małą serię | W | W | Badania raz na wariant; nie zmieniać elektroniki po badaniach |
| B6 | Uzależnienie od jednego MCU z Chin (dostępność, ceny) | N | Ś | Firmware z warstwą HAL; PCB z alternatywnym footprintem — dopiero w etapie 3 |
