# Analiza materiałów wejściowych

Przejrzano [README projektu](README.md) i [ilustrację](assets/detekcja-stron-koncepcja.png). Sprawdzono bilans pinów, idealne i skrajne poziomy ADC, topologię kanałów, wiarygodność listy zakupów i podstawowe źródła prawne. Stan sprawdzenia źródeł 7 grudnia 2026 r.

## Co wynika z ilustracji i README

| Obserwacja | Ocena i skutek |
|---|---|
| Ilustracja pokazuje przycisk dźwiękowy i nazywa pierwszą pozycję okładką | Założenie produktowe to A, B i LED. Okładka ma mieć osobną informację o zamknięciu, bo pierwsza otwarta rozkładówka i stan zamknięty mogą mieć ten sam kod `00000`. |
| Języczki są narysowane przy odsłoniętej krawędzi, a styki w przekroju grzbietu | Rysunek nie ustala punktu przechwycenia języczka ani osi jego ruchu. Powrót musi dać się zrealizować z obu kierunków, przy zmianie wysokości prawego stosu do około 8 mm pod daną kartką przy czterech podkładkach 2 mm. Mierzyć też pochylenie i skręcenie. |
| „Niezawodny i tani” to opis ilustracji | Hipoteza. Sama cena arkusza metalu pomija wykonanie sprężyn, montaż, odrzuty i trwałość docisku. Niski prąd wejścia GPIO może być poniżej referencyjnego minimalnego obciążenia nawet dla wyłącznika do małych obciążeń. |
| Języczek trzyma blaszkę odgiętą podczas składowania | Próba po 48 godzinach postoju potrzebna osobno. Powtarzane przewracanie sprawdza tarcie, a postój sprawdza odkształcenie kartonu, docisk i powrót sprężyny. |
| Przekrój zakłada stałe odstępy po pionie | Przy grzbiecie introligatorskim brak wspólnej, sztywnej osi. Wyznaczyć obwiednię ruchu na realnej kartce. Szczęka przy sztywnej krawędzi stanowiska dowodzi jedynie działania styków w tej geometrii. |
| Dwie warstwy tektury 2 mm | Dają ponad 4 mm po doliczeniu okleiny i spoiny. Dwa arkusze po 0,8–1,0 mm albo profil o zmierzonej grubości około 1,5–2 mm są odpowiednim kierunkiem do prób. |
| Pięć niezależnych kanałów tworzy sześć prefiksów `00000…11111` | Poprawne przy przewracaniu kolejnych kartek. Trzy kanały monotoniczne dają cztery stany. Kodowanie trzech bitów umożliwia sześć pozycji dopiero przy osobnym odczycie pełnego wzoru danej pozycji. Błędne położenie może dać poprawny, sąsiedni prefiks. |
| ADC przy identycznych gałęziach `100 kΩ` | Tworzy klasę równoważności po liczbie zwarć. Dla wzorcowego `11100` istnieje 9 innych masek z trzema zwarciami, które mają ten sam idealny odczyt. |
| NOT oraz LATCH | Tablice WIRE, NOT, AND, OR i XOR są poprawne dla kolejności A/B w README. Współaktywacja NAND SR jest stanem niedozwolonym klasycznej komórki. Zachowanie `11 → zachowaj` wymaga blokady z weryfikacją czasową albo odpowiedniej logiki programu. Strona NOT może świecić stale bez limitu bezczynności. |
| Ilustracja podpisuje zasilanie `3,3–5 V`, wartości odpowiadają `3,0 V` | Wartości napięć należy przeliczać do rzeczywistego VDD. Wejście ADC dzielnika i jego odniesienie mają należeć do tej samej domeny napięcia. |

Dla przykładu D2F-01 producent podaje jako obciążenie odniesienia 1 mA przy 5 V. Wstępne działanie na GPIO przy prądzie rzędu dziesiątek µA świadczy jedynie o działaniu tej próbki w takich warunkach. [Karta D2F](https://omronfs.omron.com/en_US/ecb/products/pdf/en-d2f.pdf).

## Sprawdzenie sieci 22 kΩ / 100 kΩ

Gdy `n > 0`, rezystancja dolna to `100 kΩ / n`, `Vadc/VDD = 1/(1+0,22n)`, a prąd `I = VDD × (1 − Vadc/VDD) / 22 kΩ`. Górna rezystancja widziana przez ADC to 22 kΩ przy rozwarciu i 10,48 kΩ przy pięciu zwarciach. Policzono kod idealny przez `1023 × Vadc/VDD` i skrajności wyłącznie dla rezystorów ±1%. Rzeczywisty 10-bitowy ADC kwantyzuje i ma dodatkowe błędy.

| n | Vadc/VDD | Vadc przy 3,0 V | Vadc przy 4,5 V | Kod idealny po zaokrągleniu | Skrajne kody modelu ±1% |
|---:|---:|---:|---:|---:|---:|
| 0 | 1,0000 | 3,000 | 4,500 | 1023 | 1023,0–1023,0 |
| 1 | 0,8197 | 2,459 | 3,689 | 839 | 835,5–841,5 |
| 2 | 0,6944 | 2,083 | 3,125 | 710 | 706,1–714,7 |
| 3 | 0,6024 | 1,807 | 2,711 | 616 | 611,4–621,2 |
| 4 | 0,5319 | 1,596 | 2,394 | 544 | 539,0–549,2 |
| 5 | 0,4762 | 1,429 | 2,143 | 487 | 482,0–492,3 |

Progi 931, 774, 663, 580 i 516 z README są odpowiednie jako pierwsze ustawienie dla modelu idealnego. Najmniejsza konserwatywna przerwa między pasmami tolerancji wynosi około 46,8 kodu (pozycje 5 i 6). Prąd przy pięciu zwarciach wynosi 71,4 µA i 107,1 µA odpowiednio przy 3 i 4,5 V. Pomiar musi uwzględnić styk, upływ, ustalanie ADC i spadek na kluczu. Dzielnik pozbawiony zasilania pomiędzy próbkami wymaga niezależnego źródła wybudzenia lub okresowego odpytywania. [Dokumentacja ADC Microchip](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU08/ProductDocuments/DataSheets/ATtiny202-204-402-404-406-DataSheet-DS40002318A.pdf#page=386).

## Koszty i źródła wejściowe

- Suma ośmiu pozycji zakupowych według podanych w README widełek wynosi 61–99 PLN przy zakupie wszystkich pozycji. Węższy zestaw wynosi 26–39 PLN. Sprawdziłem jego skład i ceny odniesienia w [BOM](bill-of-materials.codex.md) i [kosztorysie](cost-estimation.codex.md).
- Karta produktu Hacky Labs pokazuje 36 EUR za jeden egzemplarz w sklepie UE. Producent opisuje fototranzystory oraz wpływ oświetlenia na odczyt. Własny projekt i ewentualne badanie swobody działania to osobne zadania. [Sklep UE](https://hackylabs.com/en-eu/products/computer-engineering-for-babies), [opis techniczny](https://hackylabs.com/pages/technical-details).
- Publiczny przykład Printedin 15 × 15 cm przy 100 sztukach stanowi punkt odniesienia dla zwykłego bloku. Wymaga potwierdzenia konfiguracji, kraju rozliczenia i ceny bloku z własnym wykrojem. [Porównanie Printedin dla Polski](https://printedin.com/pl/board-book-printing-compared).
- Odczyt styków, żywotność, rzeczywiste ceny serii, wiek docelowy i klasyfikacja wymagają dalszych dowodów. [Ryzyka i źródła prawne](risks.codex.md).
