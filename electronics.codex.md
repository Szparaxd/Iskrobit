# Elektronika stanowiska jednej kartki

## Połączenia A0

Projekt dla potwierdzonego Uno R3 lub zgodnego 5 V z ATmega328P. Sprawdzić nadruk płytki, mikrokontroler, rodzinę logiki oraz pinout. Dla innego modelu przypisać dostępne piny i użyć jego własnego VDD. Arduino zasila USB, a wszystkie sygnały mają wspólne GND. Moduły o nieznanym wyjściu wymagają identyfikacji pinów przed podłączeniem. [Arduino UNO R3](https://docs.arduino.cc/hardware/uno-rev3/), [karta ATmega328P](https://docs.arduino.cc/resources/datasheets/ATmega328P-datasheet.pdf).

```text
Kanał stykowy M1/M2/M3/M4
VDD ── 10 kΩ ──●── D2 (INPUT bez wewnętrznego pull-up)
               └── styk ── GND

Kanał optyczny O2, TEPT4400
VDD ── 10 kΩ ──●── A0
               └── kolektor TEPT4400, emiter ── GND

Opcjonalnie znacznik odniesienia
VDD ── 10 kΩ ──●── D3 (INPUT)    wejście niezależnego czujnika położenia
               └── styk odniesienia ── GND
```

- D2 w stanie niskim oznacza fizyczne zwarcie. Krańcówkę M4 podłączyć `COM → GND, NO → D2`. W dodatkowej próbie `NC → D4` z własnym podciąganiem 10 kΩ pozwoli obserwować oba tory. Przypisanie stanu `right` i `left` ustalić osobno dla każdej kasety po próbie multimetrem. Footprint TACT może mieć cztery nóżki połączone w dwie pary, więc potwierdzić pary przed włożeniem w płytkę stykową. Prąd zwarcia wyniesie około 0,5 mA przy VDD 5 V i 10 kΩ. Drugi punkt 47 kΩ daje około 0,106 mA. Wyniki porównywać przy obu prądach, a rezystancję styku mierzyć przy odłączonym zasilaniu. Krótkie przewody prowadzić nieruchomo i odciążyć przy kasetach.
- Przy TEPT4400 światło obniża napięcie na A0. Zacząć od 10 kΩ, użyć 47 lub 100 kΩ przy małej różnicy sygnału i ewentualnego nasycenia szukać przy najjaśniejszej próbie. Po zmianie kanału ADC odrzucić pierwszą próbkę w konfiguracji o dużej impedancji i uzasadnić czas ustalania pomiarem. Opcjonalne 10 nF z A0 do GND daje górny rząd `τ = R × C = 1 ms` przy 100 kΩ. Uwzględnić przynajmniej około 5 ms po skoku, jeśli kondensator został zamontowany. Przy krótkich impulsach IR pominąć go lub wydłużyć impuls na podstawie pomiaru. Sprawdzić orientację elementu z rysunkiem producenta. [Vishay TEPT4400](https://www.vishay.com/docs/81341/tept4400.pdf).
- O3/O5 z elementów dyskretnych. Anoda emitera przez ogranicznik prądowy do VDD, katoda do niskostronnego MOSFET-a. Bramka przez 100 Ω z D6 i 100 kΩ do GND. MOSFET dobrać do gwarantowanych parametrów przy napięciu bramki danego modelu płytki. Dla 5 V zacząć od 390 Ω (około 10 mA przy `Vf = 1,2 V`, bez istotnego spadku na kluczu) i zweryfikować prąd. Detektor z własnym `10 kΩ` do VDD, kolektor do A1, emiter do GND. Mierzyć `delta = ADC_OFF − ADC_ON`. Czas impulsu dobrać oscyloskopem lub serią próbek i sprawdzić, czy OFF i ON nie są stale przy szynie. Moduł LM393 można użyć na początku jako zasilany ciągle czujnik, jeśli rozpoznano wyjścia i poziomy. Rozdzielny impuls emitera wymaga dostępu do jego toru. [TCRT5000](https://www.vishay.com/docs/83760/tcrt5000.pdf), [TCST2103](https://www.vishay.com/docs/81147/tcst2103.pdf).

## Zachowanie diagnostyczne

Wersja stanowiskowa ma odczytywać sygnał co 5 ms i zapisywać numer próbki, czas i wartości surowe do CSV przy 115 200 b/s. Wyróżnić log podczas przejścia i krótkie okno kontrolne w stanie ustalonym. Skrócić rekord próbki do zmiennych liczbowych i trzymać metadane w nagłówku sesji lub logować z bufora. Przykładowe 79 bajtów rekordu × 200 Hz × 10 bitów/bajt daje 158 kb/s, co przekracza limit. Rozdzielić próbkowanie od wysyłania, zapisywać z częstotliwością 50 Hz plus zdarzenia albo podnieść szybkość po potwierdzeniu stabilności i raportować luki. Dla 5 ms i drgań krótszych niż okres próbkowania użyć oscyloskopu, analizatora lub przerwania z przypisanym czasem.

Filtr pierwszej próby akceptuje kandydata po 50 ms bez zmiany. Optyczny próg i histerezę ustala się z danych treningowych. Podczas walidacji progi są zamrożone. Dla drgań mechanicznych mierzyć różnicę między sygnałem pierwszym, surowym ustabilizowaniem i akceptacją. W stanie ustalonym prawda odniesienia pochodzi od położenia kartki utrwalonego na nagraniu lub przy niezależnym znaczniku. [Protokół i CSV](test-plan.codex.md).

## Bilans wyprowadzeń A2/A3

ATtiny404 w SOIC-14 ma 12 GPIO łącznie z PA0, czyli 11 po rezerwacji UPDI. Przykładowe mapowanie obudowy SOIC-14: `S1…S5` na `PA1…PA5`, okładka na `PB2`, A na `PB0`, B na `PB1`, LED na `PA6`, zasilanie skanu na `PA7`, rezerwa `PB3`. To 10 z 11 użytecznych linii. Piny `PA1…PA5` mają kanały ADC. Zweryfikować wariant pakietu, mapowanie odbiorników i wymagania wybudzania dla konkretnego SKU. Pola serwisowe `UPDI`, `VDD`, `GND`, pomiar prądu w szereg i dostęp do stanu okładki. [Microchip pinout i funkcje](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU08/ProductDocuments/DataSheets/ATtiny202-204-402-404-406-DataSheet-DS40002318A.pdf#page=17).

ATtiny402 w SOIC-8 ma 6 GPIO łącznie z UPDI, czyli 5 użytecznych po jego rezerwacji. Przykład `PA1 = ADC`, `PA2 = cover`, `PA3 = buttonA`, `PA6 = buttonB`, `PA7 = led`. Odczyt ratiometryczny z VDD jako odniesieniem wymaga odpowiedniego czasu akwizycji i gdy użyty jest osobny klucz, kontroli spadku między VDD a zasilaniem dzielnika. Nie zasilać równocześnie płytki przez baterie i USB bez zweryfikowanej ścieżki zasilania. Dokumentacja rodziny rozdziela linie asynchroniczne i częściowo asynchroniczne, więc na gotowym pinoucie sprawdzić właściwy tryb zbocza/poziomu i wybudzenie z `Power-down`. Gdy zamknięta okładka ma zwierać obwód, stałe podciąganie może samo zużyć większą część budżetu prądu spoczynkowego. Preferowana hipoteza to wejście w stanie niezasilającym zamkniętego styku, np. NC zwierający dopiero po otwarciu okładki, po potwierdzeniu mechaniki i trybu przerwania. [Dokumentacja tinyAVR 0](https://onlinedocs.microchip.com/oxy/GUID-5A56DB3A-31E1-4F46-984F-39186535C84E-en-US-7/index.html).

## Energia, LED i zasilanie produktu

- Na stole USB. Dla późniejszego produktu porównać 2 × AAA z czerwoną LED o wysokiej skuteczności i 3 × AAA z większym zapasem napięcia. Dwa wyczerpane ogniwa mogą dać prąd LED niedostateczny nawet gdy MCU jeszcze działa. Dla 3 × AAA uwzględnić napięcie świeżych ogniw, częstotliwość pracy i dokładny wariant MCU. Zweryfikować krzywe napięcie–prąd konkretnej LED i akceptowalną jasność. Odsprzęganie blisko zasilania, limit prądu LED, retencja ogniw, ochrona przed zwarciem i odwrotną polaryzacją wymagają projektu zależnego od komory.
- Przykład dla 3 V, `Vf = 1,9 V`, `R = 560 Ω`: około 2 mA LED. Przy 2,0 V ten sam model daje 0,18 mA. Rzeczywiste Vf i jasność zależą od prądu i temperatury. Stale świecąca LED 2 mA zużywa 48 mAh/dobę. W scenariuszu 30 min użycia dziennie przy 1 mA średnio w użyciu i 20 µA przez pozostałe 23,5 h obciążenie to 0,97 mAh/dobę. Przy zmierzonej pojemności użytecznej 500 mAh model wskazywałby około 515 dni przed korektą na samorozładowanie, temperaturę i utratę jasności. Czas pracy wymaga pomiaru w reprezentatywnym cyklu użycia.
- Proponowany limit bezczynności do pierwszej próby użytkowej 20 s przy otwartej rozkładówce. Wybudzać przy zmianie okładki, stronie lub A/B zależnie od wybranej detekcji. Dla optyki w stanie otwartym trzeba uwzględnić w bilansie skan okresowy. Zdarzenie strony za granicą filtra i całkowite nasycenie traktować jako brak wiarygodnego stanu.
