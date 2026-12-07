# Analiza dokumentacji wejściowej — Claude

Wersja 0.1, 2026-12-07. Agent: Claude Code (Claude Opus 5.5). Faza 1 (niezależna analiza).
Analizowane wejście: `README.md` (v0.1, 2026-12-07) i `assets/detekcja-stron-koncepcja.png`. Plików drugiego agenta nie czytano.

Oznaczenia stosowane we wszystkich plikach `*.claude.md`:

| Znacznik | Znaczenie |
|---|---|
| **[FAKT]** | Potwierdzone w źródle (karta katalogowa, przepis, strona producenta) albo sprawdzone obliczeniem, które można powtórzyć |
| **[DECYZJA]** | Decyzja projektowa zapisana w README lub zaproponowana przeze mnie i oznaczona jako propozycja |
| **[ZAŁOŻENIE]** | Przyjęte bez dowodu, by móc liczyć dalej |
| **[SZACUNEK]** | Liczba z niepewnością, podana z zakresem i źródłem |
| **[HIPOTEZA]** | Wymaga eksperymentu, zanim na niej oprzemy decyzję |
| **[DO DECYZJI]** | Wymaga decyzji użytkownika (rejestr w `decisions.claude.md`) |

Żaden z opisanych tu mechanizmów nie został fizycznie przetestowany. Wszystkie wnioski o działaniu są analizą teoretyczną.

## 1. Co README robi dobrze

- Rozdziela fakty, hipotezy i otwarte kwestie; nie deklaruje testów, których nie było.
- Prawidłowo stawia bezpieczeństwo i zgodność jako warunek sprzedaży, a nie dodatek.
- Słusznie traktuje Arduino jako przyrząd pomiarowy, a nie część produktu.
- Wskazuje główną wadę sieci rezystorowej (utrata tożsamości styków).
- Zakupy etapowe zamiast szerokiej listy po 5–10 sztuk.

## 2. Weryfikacja obliczeń

### 2.1. Sieć rezystorowa (README §6.4) — obliczenia poprawne, dobór rezystorów słaby

Sprawdzone skryptem [`tools/adc-ladder.claude.py`](tools/adc-ladder.claude.py) (worst-case po wszystkich kombinacjach tolerancji).

- **[FAKT]** Wzór `Vadc = VCC / (1 + n·22/100)`, tabela napięć, kody ADC (1023, 839, 710, 616, 544, 487), progi (931, 774, 663, 580, 516) i prąd dzielnika (71 µA przy 3 V, 107 µA przy 4,5 V) są poprawne.
- **[FAKT]** Najmniejszy odstęp między poziomami to tylko 57 kodów (n=4→5). Przy rezystorach 5% najgorszy przypadek zostawia 6 kodów marginesu, przy 1% — 47 kodów.
- **Propozycja:** rezystory dobrane na równe odstępy: R0 = 22 kΩ, R1..R5 = 120k, 82k, 47k, 27k, 10k (szereg E24). Nominalne kody: 1023, 865, 705, 533, 374, 207; minimalny odstęp 158 kodów, worst-case przy 5% ≥ 109 kodów, przy 1% ≥ 149. Koszt identyczny, prąd przy n=5: 109 µA przy 3 V (dzielnik i tak należy zasilać impulsowo z GPIO).
- **Korekta po recenzji Codexa (`communication/reviews/0001.codex.md` §3):** różne wartości **nie** dają wiarygodnej diagnostyki. Niedozwolona maska `00100` (sam S3, 47k) daje 696,8 kodu, a dozwolona `11000` (120k‖82k) — 704,7 kodu; przy ±1% zakresy się nakładają. Dobór E24 poprawia tylko margines między dozwolonymi pozycjami. Pełna diagnostyka wymaga osobnych wejść.

### 2.2. Kodowanie pozycji

- **[FAKT]** Stwierdzenie z README §5, że k czujników w układzie „narastającego odsłaniania” daje tylko k+1 stanów, jest prawdziwe dla każdej metody, w której stan czujnika zmienia się monotonicznie z numerem strony (otwory, języczki, cienie). Każdy taki czujnik przełącza się co najwyżej raz. Do 6 pozycji potrzeba 5 czujników — chyba że czujnik mierzy wielkość analogową (odległość, liczbę kartek), co rozważam w `page-detection.claude.md`.
- **[FAKT]** Funkcja `readPageIndex()` z §6.3 poprawnie wykrywa niespójny prefiks. Nie wykrywa natomiast sytuacji „ostatni styk prefiksu nie domknął się”: odczyt jest wtedy spójny, ale o 1 za mały. README to zauważa; jedyną obroną jest czas stabilizacji i ewentualna redundancja.

### 2.3. Ekonomia (README §10)

- **[FAKT]** 79 PLN brutto / 1,23 = 64,23 PLN netto — poprawnie.
- **Błąd w rozumowaniu:** przykład zakłada, że cała kwota netto trafia do producenta. Przy sprzedaży przez sieci księgarskie lub zabawkowe pośrednik zatrzymuje typowo 35–50% ceny netto **[SZACUNEK, średnia pewność — do potwierdzenia rozmową z dystrybutorem]**. Producent dostaje wtedy ok. 32–42 PLN netto, a nie 64 PLN. Przy koszcie wytworzenia 25 PLN marża producenta spada do 7–17 PLN na pokrycie zwrotów, marketingu, badań i zysku. Model cenowy jest rozwinięty w `cost-estimation.claude.md`.
- **[DO DECYZJI]** Kanał sprzedaży (własny sklep / marketplace / dystrybucja) zmienia dopuszczalny koszt wytworzenia prawie dwukrotnie.

## 3. Błędy konstrukcyjne i problemy koncepcji M1 (języczki przy grzbiecie)

### 3.1. Krytyczne

1. **Kolizja geometrii z oprawą kartonową.** W książce kartonowej kartka obraca się wokół przegubu przy grzbiecie. Język wysunięty o 12–15 mm *za* oś przegubu (w stronę grzbietu, jak na rys. 5 ilustracji) porusza się po łuku o promieniu 12–15 mm w przeciwną stronę niż kartka i musi przejść przez przestrzeń zajętą przez grzbiet okładki, styki i języki sąsiednich kartek. Oś obrotu kartki kartonowej nie jest stała: przegub z papieru/płótna ma luz rzędu milimetrów i zmienia się z grubością stosu. Szczelina między blaszkami musi być rzędu ułamka milimetra. **[HIPOTEZA wymagająca falsyfikacji]** — moja ocena: wysokie prawdopodobieństwo, że mechanizm nie zadziała powtarzalnie bez sztywnej osi.
2. **Odsłonięte metalowe styki w grzbiecie**, w miejscu, w które dziecko wkłada palce i ślinę. README samo zakazuje odsłoniętych elementów metalowych (§6.1 wariant M2, §12). Te dwa wymagania są ze sobą sprzeczne, dopóki styki nie zostaną zamknięte w obudowie, do której język wchodzi przez szczelinę.
3. **Zużycie kartonu.** Język z tektury, wsuwany między sprężyny tysiące razy, ściera się, rozwarstwia i chłonie wilgoć. Brak materiału pokrycia o znanej trwałości.

### 3.2. Wysokie

4. **Prądy styków „suchych”.** Przy pull-up 20–50 kΩ albo sieci 100 kΩ przez styk płynie 30–150 µA. Miedź i brąz bez złocenia tworzą tlenki; przy tak małym prądzie i małej sile docisku rezystancja styku jest niestabilna. Typowe rozwiązanie przemysłowe to złocenie i ruch ścierający, co podnosi koszt.
5. **Montaż ręczny pięciu sprężyn** z dokładnością dziesiątych części milimetra w kartonowym grzbiecie — trudny do skalowania; koszt robocizny może przekroczyć koszt elektroniki.
6. **Zależność od drukarni.** Języki w grzbiecie nie są standardową operacją oprawy kartonowej; wymagają niestandardowego wykrojnika i najpewniej ręcznego montażu bloku w obudowie.

### 3.3. Niespójności ilustracji (README sam zastrzega, że to koncepcja)

- Rys. 1 pokazuje języki S1–S5 na górnych krawędziach stron po stronie brzegu (fore-edge), rys. 5 — przy grzbiecie. Konstrukcja nie jest jednoznaczna.
- Tabela na rys. 4 opisuje pozycję 1 jako „okładkę”; README §6.2 używa „pozycji 1” jako pierwszej rozkładówki. Należy ujednolicić: proponuję *pozycja 1 = pierwsza rozkładówka po okładce*.
- `VCC (3,3–5 V)` na schemacie i napięcia liczone dla 3,0 V — README to odnotowuje.
- Ilustracja zawiera przycisk dźwiękowy — poza zakresem.

## 4. Weryfikacja pozostałych założeń

| # | Założenie z README | Ocena | Uzasadnienie |
|---|---|---|---|
| Z1 | Potrzebny osobny czujnik okładki | **Kwestionuję** | Jeśli pozycja 1 to funkcja WIRE (LED świeci tylko przy wciśniętym A), to „zamknięta” = „pozycja 1” nie powoduje poboru prądu ani dziwnego zachowania. Wystarczy automatyczne usypianie po bezczynności i wybudzanie przyciskiem. Oszczędza czujnik, pin i logikę. **[DO DECYZJI D-08]** |
| Z2 | Sieć rezystorowa na 1 ADC jako cel | **Warunkowo** | Ma sens tylko dla czujników stykowych i MCU z 8 nóżkami. Dla czujników optycznych (każdy kanał jest analogowy) i MCU z 14–20 nóżkami nie daje oszczędności. |
| Z3 | 3 × 74HC00 jako architektura bez MCU | **Odrzucam jako produkcyjną** | Funkcje + latch + selekcja strony (enkoder 74HC148 + mux 74HC151 + logika dla SPST) to 5–7 układów i kilkadziesiąt połączeń. Koszt i montaż wielokrotnie wyższy niż jeden MCU za kilkadziesiąt groszy. Dziecko nie widzi bramek, więc „autentyczność” nie ma wartości dydaktycznej w produkcie (może mieć w wersji dla starszych dzieci/warsztatów). |
| Z4 | ATtiny402 jako MCU produkcyjny | **Za mało pinów dla optyki** | 5 linii I/O (PA0 to UPDI) wystarcza na: 1 ADC + A + B + LED. Przy 5 osobnych kanałach optycznych potrzeba 9–10 linii → ATtiny404/1614, CH32V003, PY32F002A. Porównanie w `electronics.claude.md`. |
| Z5 | Książka 150×150, tektura 1,5–2 mm | **Akceptuję jako założenie** | Do potwierdzenia ofertą drukarni (grubości standardowe). |
| Z6 | Panel z prawej strony (przy brzegu), poszerzenie o 35–45 mm | **Akceptuję i wykorzystuję** | Panel przy brzegu stron umożliwia detekcję przez języki indeksowe nad panelem — patrz `page-detection.claude.md`, wariant T-IR. |
| Z7 | Cena 69–89 PLN | **Niezweryfikowane** | Hipoteza biznesowa; konkurent kosztuje 33 USD / 36 EUR (wg README, sprawdzam w `cost-estimation.claude.md`). |
| Z8 | Brak baterii pastylkowych i magnesów | **Popieram** | Ryzyko połknięcia; obostrzenia norm. Magnes w kartce wyklucza wariant Hall (patrz `page-detection.claude.md`). |
| Z9 | Debounce 50–150 ms, cel <200 ms | **Rozsądne** | Przy optyce filtr cyfrowy ~100 ms + pomiar 20 Hz mieści się w budżecie. |
| Z10 | „1 = zwarty styk” w tabelach | **Poprawne** | Dobrze odróżnione od poziomu GPIO przy INPUT_PULLUP. |

## 5. Luki w dokumentacji wejściowej

1. Brak docelowego wieku — od tego zależą wymagania norm, konstrukcja komory baterii, testy gryzienia i małych części. To decyzja nr 1 (`decisions.claude.md`, D-01).
2. Brak modelu kanału sprzedaży i marż (pkt 2.3).
3. Brak wymagań dotyczących trybu pracy: jak długo LED może świecić w trybie NOT bez interakcji, co po wybudzeniu, czy jest wyłącznik.
4. Brak rozróżnienia „koszt części” vs „koszt wytworzenia” vs „koszt dostarczonego produktu” w jednym modelu — uzupełniam w `cost-estimation.claude.md`.
5. Brak kryterium wyboru rozwiązania — proponuję macierz ważoną priorytetami użytkownika (`recommendations.claude.md`).
6. Brak analizy obsługi przez dziecko: palec w otworze, ciągnięcie za języki, przewracanie kilku kartek naraz, książka trzymana pionowo. Uwzględniam w planie testów.

## 6. Wnioski

1. **Główna koncepcja M1 (sprężynki w grzbiecie) ma moim zdaniem najwyższe ryzyko spośród rozważanych** — geometria, odsłonięty metal, trwałość kartonu i robocizna. Proponuję obniżyć jej priorytet i zostawić jedną szybką próbę dla porównania, zamiast zaczynać od niej.
2. Najkorzystniejszy dla seryjnej produkcji wydaje się układ, w którym **cała elektronika (łącznie z czujnikami) jest na jednej płytce montowanej maszynowo, a kartki niosą tylko kształt wycięty przez drukarnię**. Wtedy montaż książki to wklejenie bloku i przykręcenie płytki. To kryterium spełniają warianty optyczne.
3. Proponuję nowy wariant **T-IR: języki indeksowe przy brzegu stron nad panelem + odbiciowe czujniki IR na płytce panelu** (szczegóły w `page-detection.claude.md`). Każdy czujnik widzi dokładnie jedną kartkę, więc mamy tożsamość stron i pełną diagnostykę, a języki indeksowe ułatwiają małym dzieciom przewracanie stron.
4. MCU zamiast bramek; wybór między CH32V003, PY32F002A i ATtiny404 po porównaniu ceny i prądu uśpienia.
5. Czujnik okładki niepotrzebny, jeśli pozycja 1 = WIRE i jest auto-uśpienie.
