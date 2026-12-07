# Iskrobit — Klik! Od zera do jedynki

> Dokument startowy projektu, przekazywany do Codexa. Wersja 0.1, 2026-12-07. Stan: koncepcja i plan eksperymentów; brak działającego, zweryfikowanego prototypu. Dokument nie jest instrukcją produkcji gotowej zabawki ani opinią prawną.

## 1. Nazwa i wizja produktu

| Pole | Propozycja robocza |
|---|---|
| Marka / przyszła firma | **Iskrobit** |
| Pierwsza książka | **Klik! Od zera do jedynki** |
| Podtytuł | Moja pierwsza książka o elektronice cyfrowej |
| Hasło | Małe palce, wielkie odkrycia. |
| Repozytorium | `iskrobit-book` |
| Rynek początkowy | Polska, język polski |

Iskrobit łączy skojarzenie z iskrą i bitem, pozwala rozbudować markę o inne produkty STEM. Klik! opisuje interakcję dziecka z książką. Alternatywy: marka Bitoludki, Iskra i Bit, MikroIskra; tytuł Mały Elektronik, Co robi prąd?, Dwa przyciski i milion pomysłów. Nazwy nie zostały sprawdzone w rejestrach znaków, firm ani domen; nie zamawiać identyfikacji wizualnej przed weryfikacją. Formalna nazwa przedsiębiorcy będzie zależała od formy działalności.

Celem jest autorska, przystępna cenowo polska książka kartonowa z prostą elektroniką, pokazująca związek przyczyny i skutku: naciśnięcie jednego lub dwóch przycisków wpływa na światło diody zależnie od otwartej strony. Produkt ma konkurować ceną, prostotą, trwałością i lokalizacją, nie być tłumaczeniem lub kopią istniejącej książki.

## 2. Kontekst, konkurencja, wymagania

Inspiracja: *Computer Engineering for Babies*, Chase Roberts / Hacky Labs, ISBN 9781735208701. Oryginał oferuje dwa przyciski, LED, sześć funkcji WIRE, NOT, OR, AND, XOR, LATCH i optyczne rozpoznawanie otwartej strony. Na stronie producenta w dniu weryfikacji cena wynosiła 36 EUR w sklepie europejskim i 33 USD w amerykańskim (bez założeń o dostawie). Istnieją wersje niemiecka i holenderska; w sprawdzonym katalogu nie widać polskiego wydania. Nie jest to dowód, że nie istnieje w żadnym kanale sprzedaży.

### Priorytety

1. Maksymalnie niski **całkowity koszt wytworzenia**, nie tylko cena czujników. Liczy się czas montażu, liczba operacji, uzysk produkcyjny, trwałość i reklamacje.
2. Autorska polska treść, ilustracje, mechanika, elektronika i firmware. Nie kopiować wyglądu lub tekstu konkurenta.
3. Automatyczny wybór funkcji po przewróceniu strony. Bez aplikacji, Bluetooth, Wi-Fi i ekranu.
4. Dwa przyciski A/B i jedna LED (na MVP jednokolorowa), prosty czytelny panel dostępny w każdej pozycji.
5. Zasilanie bateryjne, bardzo małe zużycie energii, brak luźnych elementów.
6. Książka kartonowa, nie cała drukowana w 3D. Drukarka 3D służy do obudowy, uchwytów, prowadnic, przyrządów i prób mechanicznych.
7. Bezpieczeństwo gotowej zabawki i zgodność prawna są warunkiem sprzedaży, a nie dodatkiem na koniec.

### Zakres i kryteria robocze

- MVP: sześć pozycji edukacyjnych (pięć zmian położenia między pierwszą i ostatnią pozycją). Sposób otwierania okładki i jej osobna detekcja pozostają do ustalenia.
- Format bloku: około 150 × 150 mm, tektura około 1,5–2 mm na gotową kartkę, zaokrąglone narożniki. Panel z elektroniką może poszerzyć dolną okładkę o 35–45 mm.
- Proponowana cena detaliczna do zweryfikowania z rynkiem: 69–89 PLN brutto; ambitny wariant 59 PLN. To hipoteza biznesowa, nie uzgodniona cena ani prognoza popytu.
- Grupa wiekowa nie jest jeszcze formalnie określona. Założenie produktu dla małych dzieci wymaga szczególnej oceny ryzyka, zwłaszcza wieku poniżej 36 miesięcy. Nie obchodzić wymagań samym oznaczeniem 3+.
- Nie jest konieczne zachowanie sześciu dokładnie tych samych lekcji co u konkurenta. Kolejność i wybór treści mogą się zmienić, by stworzyć własne doświadczenie dydaktyczne.

## 3. Treść edukacyjna i logika

Propozycja robocza funkcji, nie finalny tekst stron. A/B = 1 gdy przycisk wciśnięty, LED = 1 gdy świeci.

| Pozycja | Roboczy temat | Funkcja | 00 | 01 | 10 | 11 |
|---|---|---|---:|---:|---:|---:|
| 1 | Zapal światełko | WIRE = A | 0 | 0 | 1 | 1 |
| 2 | Na odwrót | NOT = !A | 1 | 1 | 0 | 0 |
| 3 | Zróbmy to razem | AND = A & B | 0 | 0 | 0 | 1 |
| 4 | Jeden wystarczy | OR = A \| B | 0 | 1 | 1 | 1 |
| 5 | Dokładnie jeden | XOR = A ^ B | 0 | 1 | 1 | 0 |
| 6 | Zapamiętaj światło | LATCH / pamięć | zachowaj | zgaś | zapal | zachowaj* |

\* Proponowane zachowanie programowe, wymagające decyzji. Klasyczny sprzętowy SR latch z NAND ma niedozwoloną kombinację obu aktywnych wejść; należy dodać blokadę/priorytet albo zmienić lekcję. Ustalić reset po wejściu w tryb (proponowane LED wyłączona), zachowanie przy opuszczeniu trybu i po wyłączeniu zasilania.

Dalsze pomysły (po MVP): licznik kliknięć, rytm, sekwencje, RGB, NAND/NOR, prosta pamięć wielobitowa. Ilustracje i metafory przygotować od zera; standardowe tablice prawdy i symbole logiczne są faktami/konwencjami, nie kopiować autorskich grafik.

## 4. Mechanika książki

### 4.1. Ręczny prototyp

Materiały: szara tektura introligatorska (nie falista), klej PVA, taśma introligatorska płócienna 30–40 mm, papier z własnym nadrukiem, czarny/biały brystol, nożyk, linijka metalowa, mata. Na początek bez ilustracji i elektroniki.

- Wykonać dwie próbne rozkładówki o wymiarze zamkniętym ok. 150 × 150 mm. Kartonowe panele połączyć elastycznym materiałem z początkową szczeliną 3–4 mm; zweryfikować promień zgięcia, grubość i luz.
- Można wykonać blok przez sklejanie sąsiednich rozkładówek plecami. Uwaga: sklejenie dwóch paneli z tektury 2 mm daje kartkę o grubości około 4 mm + klej/papier, nie 2 mm. Jeśli stosujemy tę metodę, testować także tekturę 0,8–1 mm lub inne rozwiązanie zapewniające docelową grubość.
- Nie zaklejać elastycznego przegubu sztywnym klejem na całej szerokości. Sprawdzić kierunek włókien papieru, płaskość, odkształcenia po wysychaniu i swobodę przewracania całego stosu.
- Alternatywny prototyp mechaniczny: metalowe kółka introligatorskie, średnica około 32 mm, otwory około 6 mm. Łatwy montaż, ale duży luz i ryzyko odłączenia małych części; tylko stanowisko dla dorosłych, nie rozwiązanie docelowe.
- Wariant pełnego druku 3D (kartki 2,4–3 mm, oś 3 mm, zawias zewn. 10–12 mm) pozostaje opcją do prób grzbietu, nie preferowaną technologią produkcji. Wcześniejsza idea wspólnej osi wymaga rozwiązania kolizji i zmiennej wysokości stosów.

### 4.2. Obudowa i panel

Preferowana konstrukcja: kartonowy blok przytwierdzony do tylnej obudowy, z prawej strony stały panel z A, B i LED, który nie wymaga otworów na przyciski w każdej kartce. Moduł czujników ma być wymienny w prototypie. Obudowa 3D z oddzielną przykręcaną pokrywą baterii i kanałami przewodów.

P1S z AMS jest dostępna; druk PLA na prototypy, ewentualnie PETG na kolejne iteracje techniczne, bez założenia zgodności materiału dla zabawki. Start: dysza 0,4 mm, warstwa 0,2 mm, 4 ściany, 20–30% wypełnienia, luz montażowy 0,2–0,3 mm na stronę; wszystkie parametry do dopasowania po pomiarach. Projekt parametryczny OpenSCAD lub FreeCAD; elektronikę później w KiCadzie. Nie projektować finalnego STL, zanim nie będą znane rzeczywiste wymiary części, stosu kartek i ruchu grzbietu.

## 5. Detekcja strony — przegląd rozwiązań

| ID | Rozwiązanie | Atuty | Wady i ograniczenia | Status |
|---|---|---|---|---|
| M1 | Kartonowe języczki izolujące pary blaszek sprężystych | Potencjalnie bardzo niski koszt, pasywne, działa w ciemności | Tarcie, utlenianie, siła wsuwania, tolerancje i złożony montaż | **Pierwszy eksperyment** |
| M2 | Przewodzący mostek z folii lub taśmy miedzianej, dwa nieruchome styki | Tania, prosta kartka bez przewodów | Wymaga pewnego docisku; klej, zużycie, odrywanie folii | Test równoległy |
| M3 | Tact switch 6 × 6 mm + krzywka/dźwignia | Tanie katalogowe części, prawdopodobnie już dostępne | Krótki skok, siła nacisku, brak ustalonego mechanizmu | Test równoległy |
| M4 | Mikrowyłącznik SPDT z dźwignią | Stabilne przełączanie COM/NO/NC, łatwy odczyt | Cena, gabaryt, montaż, klik | Kontrola odniesienia; użyć 2 posiadanych |
| M5 | Pogo piny + mostek | Kompensacja luzu, gotowe części | Cena, boczne obciążenie, zużycie, montaż | Niski priorytet, nie kupować na start |
| O1 | Fotorezystory i otwory w kartkach | Bardzo proste mechanicznie, elementy mogą być w zestawie | Światło otoczenia, wolniejsza odpowiedź, tolerancje | Test równoległy |
| O2 | 5 fototranzystorów (TEPT4400 lub tańsze odpowiedniki) + otwory | Bez mechanicznych styków, łatwa introligatornia | Ciemność, światło rozproszone, kalibracja, liczba wejść ADC | Test równoległy |
| O3 | Aktywne IR TCRT5000 (odbiciowe) | Własne źródło światła, działa w ciemności | Pobór energii, odległość, odbicie, światło słoneczne | Test 1 szt. jeśli brak w zestawie |
| O4 | Jeden fototranzystor z otworami o różnej powierzchni + referencja | Mniej czujników | Silna zależność od kąta, światła i geometrii; otwory stosu mogą zasłaniać się wzajemnie | Hipoteza, niski priorytet |

Nie wybrano finalnego czujnika. Jeśli rozwiązanie M1 jest droższe w montażu lub zawodne, preferować prostsze rozwiązanie seryjne nawet przy wyższej cenie elementów. Dodatkowe hipotezy do rozważenia dopiero po pierwszych testach: optyczna bariera z aktywnym nadajnikiem, kodowanie jednego położenia specjalnym ruchomym selektorem. Trzy czujniki w układzie narastającego odsłaniania otworów nie wystarczą do sześciu pozycji: każde odsłonięcie jest jednokierunkową zmianą, więc trzy czujniki dają tylko cztery kolejne stany.

## 6. Główna koncepcja: pięć par tanich styków i języczki izolujące

![Wizualizacja koncepcyjna systemu wykrywania stron](assets/detekcja-stron-koncepcja.png)

**Uwaga dotycząca ilustracji:** to wygenerowana koncepcja, nie rysunek warsztatowy. Pokazano przykładową książkę i przycisk dźwiękowy, który nie jest wymaganiem produktu. Napięcia w tabeli odpowiadają VCC = 3,0 V, mimo innego zakresu opisanego przy zasilaniu. Geometria blaszek, tor języczków oraz położenie grzbietu nie są zweryfikowane. Obowiązuje opis i schemat elektryczny poniżej.

### 6.1. Mechanizm M1

- Dla sześciu pozycji mamy pięć niezależnych styków S1–S5. Każdy to nieruchome pole kontaktowe i elastyczna blaszka z brązu fosforowego lub innego materiału o właściwościach sprężystych. Czysta folia miedziana nie jest dobrą sprężyną.
- Języczek nieprzewodzący, stanowiący część kartki, rozsuwa kontakty w pozycji nieprzewróconej. Po przewróceniu wysuwa się, a blaszka styka się z nieruchomym polem. Przy powrocie języczek ponownie rozsuwa styki.
- Punkty detekcji rozmieścić w pięciu osobnych strefach wzdłuż krawędzi/grzbietu. Elektronika, przewody i pola kontaktowe pozostają w nieruchomej obudowie. Ułożenie w rzeczywistej książce może wymagać bocznej prowadnicy zamiast klasycznego grzbietu.
- Startowe wymiary języczka: 12–15 mm wysunięcia, 8–10 mm szerokości (wyłącznie hipoteza z rysunku); prototypować osobno długość, grubość, fazę wejściową, docisk i luz.
- Kontakt musi mieć ogranicznik skoku i prowadnicę zapobiegającą zakleszczeniu. Sprawdzić, czy ruch kartki faktycznie wyciąga języczek, a przy zamknięciu kieruje go pomiędzy blaszki niezależnie od grubości stosu. Nie zakładać, że zwykły kartonowy zawias zapewni potrzebną precyzję.
- Pierwsza wersja: jeden styk, jedna kartka, regulowany uchwyt. Druga: trzy kartki. Dopiero trzecia: komplet pięciu styków.

Schemat funkcjonalny przekroju (nie w skali):

```text
NIEPRZEWRÓCONA:                      PRZEWRÓCONA:
    blaszka sprężysta                     blaszka sprężysta
      \_________                            \_________
 [ języczek izolujący ]                               X  styk
       ========= pole stałe                 ========= pole stałe
 ---------------------------------   ---------------------------------
 nieruchoma obudowa                  nieruchoma obudowa
 S = OPEN                            S = CLOSED
```

Wariant M2: przewodzący mostek na języczku łączy dwa nieruchome pola tylko w wybranym położeniu. Prostszy niż wkładanie języczka między dwie blaszki może okazać się mechanizm naciskowy z podatnym uchwytem. Nie stosować odsłoniętych metalowych elementów w zabawce.

### 6.2. Stany detekcji

Poniżej `1` oznacza **fizycznie zwarty styk**, nie poziom wejścia GPIO. Przy INPUT_PULLUP zwarty styk daje LOW (0).

| Pozycja | S1 | S2 | S3 | S4 | S5 | Liczba zwarć |
|---:|---:|---:|---:|---:|---:|---:|
| 1 | 0 | 0 | 0 | 0 | 0 | 0 |
| 2 | 1 | 0 | 0 | 0 | 0 | 1 |
| 3 | 1 | 1 | 0 | 0 | 0 | 2 |
| 4 | 1 | 1 | 1 | 0 | 0 | 3 |
| 5 | 1 | 1 | 1 | 1 | 0 | 4 |
| 6 | 1 | 1 | 1 | 1 | 1 | 5 |

Pierwsza pozycja i książka zamknięta mogą dać identyczny odczyt. Wymaga to oddzielnego czujnika okładki, mechanicznego wyłącznika zasilania lub innego uzgodnionego sposobu. Sam licznik styków nie rozwiązuje tego problemu.

### 6.3. Diagnostyczny odczyt cyfrowy — pierwsze testy na Arduino

Każdy styk między wejściem D2–D6 i GND, konfiguracja INPUT_PULLUP. Weryfikujemy, że zwarte styki tworzą spójny prefiks, a odczyt jest stabilny. Przykład 10100 jest niepoprawny. Należy obserwować również poprawne, lecz błędne odczyty (np. jeden niedomknięty styk na końcu prefiksu).

```cpp
const uint8_t pagePins[] = {2, 3, 4, 5, 6};

void setup() {
    Serial.begin(115200);
    for (auto pin : pagePins) pinMode(pin, INPUT_PULLUP);
}

// 0..5 = liczba przewroconych kartek; -1 = stan niespojny.
int readPageIndex() {
    int count = 0;
    bool foundOpen = false;
    for (auto pin : pagePins) {
        bool closed = digitalRead(pin) == LOW;
        if (!closed) foundOpen = true;
        else if (foundOpen) return -1;
        else ++count;
    }
    return count;
}
```

To fragment, nie kompletny firmware. Debounce 50–150 ms jako parametr do strojenia, log stanów surowych, timestamp i czas stabilizacji. Rozważyć utrzymanie ostatniej stabilnej strony przez krótki czas przejściowy, a przy długiej niespójności wygasić LED. Testować również wielokartkowe przewracanie.

### 6.4. Odczyt analogowy — sieć rezystorowa do ograniczenia liczby pinów

Docelowa hipoteza dla taniego MCU: jedna linia ADC, jeden R0 = 22 kΩ, pięć rezystorów R1..R5 = 100 kΩ z przełącznikami S1..S5. Są to równoległe gałęzie, a nie klasyczna szeregowa drabinka. Wszystkie rezystory najlepiej 1% w testach.

```text
                 VCC
                  |
                R0 22k
                  |
  ADC ------------+--------+--------+--------+--------+
                  |        |        |        |        |
                  S1       S2       S3       S4       S5
                  |        |        |        |        |
                100k     100k     100k     100k     100k
                  |        |        |        |        |
  GND ------------+--------+--------+--------+--------+
```

Dla n zamkniętych styków: `Vadc = VCC / (1 + n * 22/100)`. Dla n=0: Vadc=VCC. Przy referencji ADC = VCC odczyt jest ratiometryczny i w pierwszym przybliżeniu niezależny od napięcia baterii.

| Pozycja | n | Vadc/VCC | V przy 3,0 V | V przy 4,5 V | ADC 10-bit (idealnie, 0..1023) |
|---:|---:|---:|---:|---:|---:|
| 1 | 0 | 1,0000 | 3,000 | 4,500 | 1023 |
| 2 | 1 | 0,8197 | 2,459 | 3,689 | 839 |
| 3 | 2 | 0,6944 | 2,083 | 3,125 | 710 |
| 4 | 3 | 0,6024 | 1,807 | 2,711 | 616 |
| 5 | 4 | 0,5319 | 1,596 | 2,394 | 544 |
| 6 | 5 | 0,4762 | 1,429 | 2,143 | 487 |

Progi początkowe to środki pomiędzy sąsiednimi poziomami (931, 774, 663, 580, 516). Dodać histerezę, filtr medianowy i kontrolę odstępów między klastrami po pomiarach. Dobór rezystorów można zoptymalizować, by zwiększyć minimalny odstęp. Przy n=5 prąd dzielnika wynosi ok. 71 µA przy 3 V, 107 µA przy 4,5 V; to nie jest cały pobór urządzenia. Rozważyć okresowe włączanie dzielnika z GPIO/klucza, z uwzględnieniem spadku napięcia, upływności i czasu ustalania ADC. Sprawdzić impedancję źródła i wymagany czas próbkowania w dokumentacji MCU; opcjonalny kondensator przy ADC wymaga czasu naładowania.

**Wada krytyczna:** identyczne rezystory kodują tylko liczbę zwartych styków, nie ich tożsamość. Nie wykryjemy wielu błędów mechanicznych; każdy zestaw trzech zwarć daje taki sam wynik. Najpierw pomiary na pięciu GPIO, a następnie ocena czy oszczędność pinów uzasadnia utratę diagnostyki. Alternatywy: rezystory o różnych wartościach z analizą tolerancji, MCU z większą liczbą pinów lub inna topologia. Nie podłączać 4,5 V do ADC mikrokontrolera zasilanego 3,3 V bez właściwego dopasowania.

## 7. Optyka — niezależna ścieżka eksperymentów

Producent oryginału publicznie opisuje pięć fototranzystorów w tylnej części i stopniowe odsłanianie czujników przez otwory. W silnym świetle nawet zasłonięte czujniki reagują; oprogramowanie porównuje poziomy i historię pomiarów. Nie kopiować jego firmware, PCB ani ilustracji. Zasada fizyczna sama w sobie nie jest objęta prawem autorskim, ale sprzedaż wymaga sprawdzenia patentów.

- O1/O2: jedna płytka z 5 czujnikami, nieprzezroczyste kanały i otwory w kartkach. Najpierw jeden czujnik z rezystorami 10, 47, 100 kΩ, pomiar ADC i porównanie zasłonięty/odsłonięty w kilku warunkach światła. Przy pięciu czujnikach zbadać wartości wszystkich kanałów oraz spójność stanów. Nie deklarować działania w pełnej ciemności bez własnego światła.
- O3: TCRT5000 ma nadajnik IR i detektor; test obecności kartki, odległości od powierzchni, rodzaju papieru i silnego światła. Moduł z LM393 to wygodne stanowisko testowe, a nie optymalny komponent produkcyjny. Aktywny pomiar można wykonywać impulsowo (pomiar przy nadajniku OFF i ON), co ogranicza wpływ tła i pobór energii. Wymagana ocena emisji i bezpieczeństwa optycznego finalnego układu.
- Dla wersji bez MCU: komparator LM339/LM393 z poprawnie dobranym zakresem common-mode, pull-up dla wyjścia open-collector, histereza lub 74HC14. Koszt dodatkowych układów i problem adaptacji do oświetlenia osłabiają przewagę kosztową.
- Rozważyć surowe fototranzystory i surowy TCRT5000 zamiast modułów dopiero po działających próbach.

## 8. Architektura elektroniki: decyzja otwarta, priorytet kosztu

### A. Prawdziwe bramki bez mikrokontrolera

Wcześniejsza koncepcja: 3 × SN74HC00N (łącznie 12 bramek NAND), czwarty układ jako zapas, przyciski A/B z rezystorami pull-down, LED i rezystor ograniczający prąd, kondensator 100 nF przy zasilaniu każdego układu. SN74HC00 ma 4 bramki i zakres zasilania 2–6 V. Nie zostawiać nieużywanych wejść CMOS niepodłączonych. Dobrać prąd LED wg gwarantowanych parametrów wyjść; opcjonalnie tranzystor BC547B i rezystor bazy.

WIRE to przewód, NOT/AND/OR/XOR można zrealizować z NAND, sprzętowy latch wymaga osobnego rozwiązania resetu i obu aktywnych wejść. Trzy układy są założeniem dla samych funkcji, a nie gwarantowaną liczbą dla całego obwodu. Selekcja przez kaskadę SPDT lub 74HC151 i odpowiedni układ kodowania styków (np. 74HC148 z uwzględnieniem aktywnych stanów niskich i braku aktywnego wejścia). Dla styków SPST konieczna dodatkowa logika. Nigdy nie łączyć bezpośrednio wyjść push-pull różnych bramek. Zapewnić stan wyjścia przy przełączaniu break-before-make.

Zalety: brak firmware, autentyczna realizacja bramek, mały statyczny pobór CMOS. Wady: więcej układów, połączeń, montażu i ograniczona elastyczność. Nie wykluczać jako wersji dydaktycznej, ale nie jest automatycznie najtańsza.

### B. Arduino do badań (zalecane teraz)

Posiadana płytka Arduino, płytka stykowa, przyciski, LED. Arduino służy do pomiarów, Serial Plotter/CSV, testowania wielu czujników, progów i debounce; nie musi znaleźć się w produkcie. Najpierw odczyt indywidualnych styków, potem ADC. Nie kupować Nano jeśli posiadany zestaw działa.

### C. Tani mikrokontroler na własnym PCB (preferowana hipoteza produkcyjna)

ATtiny402 (SOIC-8, 4 KB Flash, ADC, UPDI) albo inny mały MCU z ekonomicznym montażem. Przy sieci rezystorowej: 1 ADC + A + B + LED = 4 linie; osobny czujnik okładki to 5. Zachować UPDI i pola programowania/testowania. Zweryfikować rzeczywiste przypisanie pinów i możliwość wybudzenia, referencję ADC, zasilanie i zegar. Przy większej liczbie czujników rozważyć ATtiny404 (14 pinów) lub inny wariant. Do prototypowania SOIC użyć adaptera na DIP i programatora UPDI; na razie nie trzeba kupować.

Firmware: deterministyczna tablica prawdy, tryb pamięci, filtracja styków, stan zamknięcia, usypianie, wybudzenie, ograniczenie czasu świecenia i bezpieczny stan po błędzie. Nie implementować finalnego kodu pod konkretny MCU przed wyborem mechaniki.

### Zasilanie

Na stole: USB Arduino lub 3 × AA/AAA (nominalnie 4,5 V) z właściwym połączeniem. Dla 74HC00 nie podłączać bezpośrednio 9 V z koszyka 6 × AA ani 12 V. Nie zasilać Arduino przypadkowo przez nieodpowiedni pin; sprawdzić konkretny model płytki. Dla produkcji ocenić 2 × AAA lub 3 × AAA, realne napięcia rozładowania, jasność LED, prąd w uśpieniu, odwrotną polaryzację, zwarcie, ochronę komory. Unikać baterii pastylkowych i magnesów. Żywotność baterii wyliczyć z pomiaru średniego prądu w realnym scenariuszu, nie z prądu samego MCU.

## 9. Wyposażenie i zakupy

Właściciel: Adam, programista .NET, podstawy elektroniki, posiada Bambu Lab P1S z AMS. Posiada zestaw [Forbot — budowa robota](https://botland.com.pl/zestawy-i-kursy-forbot/7868-forbot-zestaw-do-budowy-robota-kurs-on-line-5903351240130.html) oraz podstawowy zestaw Arduino, podobny do [tej oferty](https://allegro.pl/produkt/zestaw-edukacyjny-xxl-do-nauki-arduino-zasilacz-9e0fe78f-1440-4837-9ec8-f03fb696560d?offerId=13566388557). Dokładny drugi model nie jest potwierdzony.

Prawdopodobnie dostępne: Arduino, breadboard, przewody, LED, rezystory 220 Ω/1 kΩ/10 kΩ, przyciski, 2 krańcówki z dźwignią, fotorezystory/czujniki optyczne Forbota. Sprawdzić fizycznie przed zakupem; nie traktować oferty podobnego zestawu jako inwentarza. Sprawdzić multimetr, lutownicę, kondensatory, baterie, ewentualne TCRT5000 i LM393.

### Minimalne zakupy teraz (nie kompletować drogich modułów po 5–10 szt.)

| Element | Ilość | Orientacyjny koszt PLN | Po co |
|---|---:|---:|---|
| Taśma miedziana przewodząca, ok. 10 mm | 1 rolka | 10 | M2, pola kontaktowe |
| Pasek blaszki sprężystej z brązu fosforowego | 1 | 8–15 | M1, dobrać grubość w eksperymencie |
| TEPT4400 | 5 | 6–10 | O2 |
| Rezystory 22 kΩ, 100 kΩ 1% | po 10 | 2–4 | ADC, fototranzystory |
| TCRT5000 + LM393 (jeżeli brak) | 1 | 3–6 | O3 |
| Tektura introligatorska (1 lub 2 mm) | 1–2 arkusze | 8–15 | Blok książki |
| Taśma płócienna introligatorska | 1 | 10–20 | Grzbiet |
| Klej PVA | 1 | 10–15 | Introligatornia |
| Czarny/biały brystol | 2 ark. | 4 | Optyka |

Suma orientacyjna 61–99 PLN przy zakupie powyższych pozycji, bez wysyłki i narzędzi. Węższy zestaw czujników (taśma, blaszka, fototranzystory, rezystory) to około 26–39 PLN. Sprawdzić ceny i dostępność; nie są aktualną ofertą handlową. Jeżeli nie ma multimetru, nożyka, maty, linijki i narzędzi, doliczyć. Przyciski TACT i mikrowyłączniki najpierw wykorzystać z posiadanego zestawu.

### Rozszerzenie dopiero po wstępnych próbach

- SN74HC00N DIP14 (4), 74HC14 (2), 74HC151 (1–2), 74HC148 (1–2), LM339N (1–2), BC547B (5), potencjometry 10 kΩ (6), kondensatory 100 nF (20), 1 µF (10), 100 µF/16 V (3), rezystory 47 kΩ i 10 kΩ, dodatkowa breadboard.
- Koszyk 3 × AA z włącznikiem, ewentualnie adapter SOIC-DIP i UPDI dla ATtiny.
- Pogo piny P125-D (2 do pojedynczego testu, 12 tylko jeśli wybrana metoda), 4 dodatkowe SPDT i 6 modułów TCRT5000 **nie są priorytetem**. Wcześniejsza szeroka lista eksperymentalna obejmowała wszystkie te elementy, koszt ok. 207 PLN + wysyłka, z budżetem 250 PLN; obecnie preferujemy zakupy etapowe.

## 10. Koszty i strategia cenowa

Historyczne założenia z rozmowy (szacunki, nie aktualne oferty): pierwszy pełny druk 3D z Arduino 171 PLN, wariant NAND + mikrowyłączniki ok. 149 PLN, ręcznie klejona książka kartonowa z elektroniką bez Arduino ok. 90 PLN kosztu zużytych materiałów. Koszty zakupów całych opakowań są wyższe. Nie sumować tych scenariuszy — to alternatywy, a nie etapy kosztu jednej książki.

### Orientacyjne koszty czujników na 5 kanałów, nie koszt gotowego mechanizmu

| Detekcja | PLN | Główna niewiadoma |
|---|---:|---|
| Folia aluminiowa + własne styki | 0,50–1,50 | Utlenianie, montaż, trwałość |
| Miedź + blaszki sprężyste | 1–3 | Koszt przygotowania i montażu sprężyn |
| TACT | 1–3 | Mechanika docisku |
| Fotorezystory | 2,50–5 | Światło i kalibracja |
| Fototranzystory | 3–9 | Typ, ilość, warunki oświetlenia |
| SPDT | 12–18 | Gabaryt i cena |
| Pogo piny | 15–25 | Trwałość, cena, montaż |

Wartości z wcześniejszych analiz, nie wiążące oferty; nie obejmują układu odczytu, produkcji i robocizny. Ceny hurtowe trzeba zweryfikować. Wcześniej ATtiny402 oszacowano na ok. 2,2–2,4 PLN, a 3 × 74HC00 na ok. 9 PLN plus układy selekcji. Porównywanie ceny całego Arduino z samymi bramkami jest mylące; sam MCU w produkcji może być znacznie tańszy.

### Hipoteza BOM produkcyjnego (nie wycena)

| Element | Cel PLN/szt. |
|---|---:|
| MCU | 2,20 |
| Styki/elementy detekcji | 1,50 |
| 2 przyciski | 0,60 |
| LED | 0,20 |
| Rezystory/kondensatory | 0,50 |
| PCB | 2,00 |
| Styki baterii | 1,00 |
| **Suma części elektronicznych** | **8,00** |

Ten cel nie obejmuje baterii, książki, obudowy, montażu PCB, programowania, narzędzi, wysyłki, kontroli jakości, opakowań, badań i strat. Nie oznacza kosztu produkcji książki 8 PLN. Wcześniejsze prognozy 35–75 PLN/szt. przy różnych nakładach nie były ofertami i nie powinny stanowić podstawy inwestycji.

Dla przykładu: cena detaliczna 79 PLN brutto przy założeniu 23% VAT oznacza 64,23 PLN netto przed kosztami sprzedaży. Jeśli pełny koszt wytworzenia wynosi 25 PLN netto, pozostaje 39,23 PLN na logistykę, opłaty, zwroty, marketing, amortyzację i zysk. To wyłącznie ilustracja ekonomiczna; stawkę VAT i klasyfikację produktu potwierdzić z księgowym (książka z elektroniką może podlegać odmiennej klasyfikacji). Nie opierać modelu biznesowego na zaniżaniu kosztu pracy właściciela.

## 11. Produkcja seryjna / drukarnia

Szukana technologia: książka całokartonowa/board book, kaszerowanie, sztancowanie, oprawa sztywnostronicowa otwierana na płasko. Wstępny kierunek: drukarnia produkuje blok, a my dostarczamy elektronikę/obudowę i montaż albo zlecamy całość po udanym prototypie.

Potencjalne kontakty (nie potwierdzono indywidualnej wykonalności ani MOQ): [Grafkarton](https://grafkarton.pl/product/ksiazki-kartonowe/), [Gryf Direct](https://www.gryfdirect.com/), [Books Factory](https://booksfactory.pl/), [Printedin](https://printedin.com/pl), [FKD](https://fkd.pl/), [Krzesiek](https://www.krzesiek.pl/). Wcześniej przytoczony publiczny przykład Printedin 15 × 15 cm / 16 stron: 1 szt. 125 EUR, 25 szt. 9,95 EUR/szt., 50 szt. 6,20 EUR/szt., 100 szt. 4,90 EUR/szt. Dotyczył standardowej książeczki, nie naszej konstrukcji; ceny i warunki do ponownego potwierdzenia przed zamówieniem.

RFQ po ustaleniu geometrii: format 150 × 150, 6 pozycji edukacyjnych, grubość gotowych kart, CMYK dwustronny, zaokrąglenia, indywidualne otwory/języczki, sposób mocowania do obudowy, grzbiet 180°, tolerancje wykroju, odporność na wilgoć, materiały i dokumentacja dostawcy. Poprosić o osobne koszty prototypu, wykrojnika/przygotowalni, ceny dla 10/50/100/500/1000 szt., terminy, kontrolę jakości i możliwość dostarczenia próbki. Najpierw ręczny mockup, potem profesjonalny prototyp.

## 12. Prawo, własność intelektualna, bezpieczeństwo

### Prawa do produktu

- Polska ustawa o prawie autorskim art. 1 ust. 2¹: ochrona dotyczy sposobu wyrażenia, nie idei, metod i zasad działania. Art. 2: korzystanie z opracowania (np. tłumaczenie) co do zasady wymaga zgody uprawnionego. Art. 23 dotyczący użytku osobistego nie jest licencją na produkcję i sprzedaż.
- Budować niezależny produkt. Nie tłumaczyć ani kopiować oryginalnego tekstu, ilustracji, okładki, projektu PCB, kodu lub charakterystycznej identyfikacji. Nie sugerować oficjalnej współpracy z Hacky Labs. Dokumentować autorstwo i licencje zasobów. Brak ogólnej zasady „zmień 30%”.
- W dotychczasowym wstępnym wyszukiwaniu nie ustalono patentu autora ani potwierdzonych praw do wzoru/znaku dotyczących książki. **Nie jest to stwierdzenie, że takich praw nie ma.** Wcześniej znaleziono m.in. US20090026749A1, US6729543B1, US20260011263A1; status, rodziny i zastrzeżenia do sprawdzenia. Patent USA sam w sobie nie dowodzi ochrony w Polsce. Wykonać analizę FTO przez rzecznika patentowego dla konkretnego projektu przed sprzedażą; uwzględnić EP, PL i inne rynki docelowe, wzory (także potencjalnie niezarejestrowane), znaki i nieuczciwą konkurencję.
- Sprawdzić Iskrobit i tytuł książki w TMview, UPRP, EUIPO, CEIDG/KRS, domenach i wyszukiwarkach, a także podobieństwo fonetyczne. Rozważyć ochronę własnego znaku i wzoru, zanim projekt zostanie upubliczniony. Repozytorium początkowo prywatne.
- Oficjalna polska edycja oryginału wymagałaby umowy licencyjnej; na razie wybieramy niezależną markę, nie licencję.

### Zgodność i bezpieczeństwo

Produkt interaktywny przeznaczony do zabawy przez małe dzieci prawdopodobnie będzie zabawką, nawet jeśli ma formę książki. Stan na 2026-12-07: podstawą bieżących wymagań jest dyrektywa 2009/48/WE i przepisy wdrażające; rozporządzenie (UE) 2025/2509 zasadniczo stosuje się od 1 sierpnia 2030, wybrane przepisy od 1 stycznia 2026. Zweryfikować reżim obowiązujący w momencie wprowadzenia na rynek.

Przed sprzedażą: ustalić grupę wiekową, wymagania, ocenę zgodności, aktualne normy zharmonizowane i dokumentację; typowe obszary to EN 71-1 (mechanika), EN 71-2 (palność), EN 71-3 (migracja pierwiastków), EN IEC 62115 (zabawki elektryczne), EMC/RoHS, obowiązki producenta związane z bateriami, odpadami/opakowaniami/BDO i identyfikowalnością — według zakresu zastosowania. CE nie jest certyfikatem bezpieczeństwa wydanym automatycznie przez zakup zgodnych części. Potrzebna analiza zagrożeń, odpowiednie badania, dokumentacja techniczna, deklaracja zgodności, oznaczenia i instrukcja. Ustalić z laboratorium czy potrzebna jednostka notyfikowana.

Szczególne ryzyka: połknięcie oderwanych części lub baterii, dostęp do styków i przewodów, ostre krawędzie tektury/blaszek, zakleszczenie palców w grzbiecie, ślina i gryzienie, rozwarstwienie druku 3D, przegrzanie przy zwarciu, odwrotna polaryzacja, bezpieczeństwo kleju/farb/filamentu, emisja IR, higiena. Pokrywa baterii zabezpieczona narzędziem, brak odsłoniętej folii i elementów metalowych, żadnych łatwo odłączalnych magnesów ani baterii pastylkowych. Samo zastosowanie PLA/PETG lub materiału deklarowanego jako bezpieczny nie dowodzi zgodności gotowego wyrobu.

**Wszystkie obecne prototypy wyłącznie dla dorosłych do testów inżynierskich; bez udostępniania dzieciom i bez sprzedaży przed oceną zgodności.** Testy wewnętrzne nie zastępują badań wymaganych prawem.

## 13. Rejestr ryzyk

| Ryzyko | Waga | Działanie |
|---|---|---|
| Zakleszczanie języczków, zmienna wysokość stosu | Krytyczna | Fizyczna próbka 1, 3, potem 5 kartek; prowadnice i tolerancje |
| Utlenianie styków, brak docisku, małe prądy zwilżania | Wysoka | Test materiałów, siły, rezystancji, cykli; kontakt o właściwym pokryciu jeśli potrzebny |
| Zbyt pracochłonny ręczny montaż | Wysoka | Mierzyć czas na sztukę; alternatywa optyczna lub katalogowa |
| Niepoprawny odczyt ADC lub identyczna liczba zwarć | Wysoka | Log wszystkich wejść w MVP, kontrola marginesów, porównanie architektur |
| Zmienna jasność otoczenia i przenikanie światła | Wysoka dla optyki | Czarna osłona, pomiary, adaptacja lub aktywne IR |
| Pobór energii podczas spoczynku i trybu NOT | Wysoka | Czujnik zamknięcia, sleep, czasowe wygaszanie, pomiary |
| Odklejanie okładki, grzbietu, języczków | Wysoka | Test zginania, ścierania, wilgotności, mocowania |
| Osiągnięcie niskiej ceny kosztem bezpieczeństwa | Krytyczna | Safety gates, badania laboratoryjne, uwzględnić koszt zgodności |
| Konflikt patentowy/znak/wzór | Wysoka | FTO i badanie nazw przed inwestycją i sprzedażą |
| Niedoszacowany koszt druku i MOQ | Wysoka | RFQ u kilku producentów, pełny BOM i robocizna |
| Brak popytu przy docelowej cenie | Wysoka | Badanie konkurencji, rozmowy z rodzicami, prototyp demonstracyjny dla dorosłych |

## 14. Plan realizacji i testy

### Etap 0 — inwentaryzacja

- [ ] Spisać/fotografować elementy Forbot/Arduino, typ płytki, oznaczenia czujników i rezystorów, narzędzia.
- [ ] Kupić wyłącznie brakujące tanie elementy z sekcji 9.
- [ ] Utworzyć prywatne repozytorium i arkusz BOM/CSV.

### Etap 1 — mechanika i pojedynczy czujnik

- [ ] Wyciąć 2–3 małe kartki, próbny grzbiet, języczek. Zmierzyć rzeczywistą grubość, przemieszczenie przy obrocie i siłę potrzebną do powrotu.
- [ ] Wykonać pojedynczą parę styków M1 w regulowanym uchwycie; test ciągłości multimetrem i na Arduino.
- [ ] Porównać M2 z taśmą, M3 z TACT, M4 z posiadaną krańcówką; O1/O2 na fotorezystorze/fototranzystorze, O3 jeśli dostępny. Nie wymaga pełnej książki.
- [ ] Zmierzyć czas i liczbę błędów co najmniej 100 cykli dla każdego prototypowego mechanizmu. Wybrać 2 najbardziej obiecujące.

### Etap 2 — sześć pozycji i odczyt

- [ ] Wykonać kartonowy blok i kompletny moduł 5 kanałów dla zwycięskich metod.
- [ ] Logować stan oczekiwany, stan surowy, odczyt strony, stabilizację, kierunek, czas i warunki testu.
- [ ] Porównać osobne GPIO oraz sieć rezystorową; zmierzyć marginesy ADC, zużycie energii i błędne stany.
- [ ] Sprawdzić wszystkie 6 pozycji, kierunki przewracania, szybkie/wielokartkowe zmiany, niedomknięte strony, nachylenie, zamkniętą okładkę, zmianę zasilania. Dla optyki ciemność, sztuczne światło i mocne światło dzienne; dokumentować lux jeśli dostępny.
- [ ] Cel wstępny: poprawny stabilny odczyt w <200 ms od ustalenia kartki, bez samoczynnych zmian na ustalonej stronie. Test 1000 zmian, następnie 5000–10000 cykli dla finalisty, z raportem liczby błędów (cel zero błędów w danej próbce, nie deklaracja bezawaryjności). Sprawdzić zużycie, rezystancję, odklejenia i koszt montażu. Są to cele inżynierskie, nie normy bezpieczeństwa.

### Etap 3 — elektronika i ergonomia

- [ ] Zrealizować i przetestować tablice prawdy oraz pamięć na Arduino; opcjonalnie porównać rzeczywiste bramki NAND.
- [ ] Zdecydować o docelowym MCU lub bramkach na podstawie BOM, pomiarów i wymaganych pinów.
- [ ] Określić sposób wykrywania zamknięcia, wybudzania i zasilania; pomiar prądu w spoczynku, na aktywnych stronach i podczas świecenia.
- [ ] Zaprojektować parametryczny model obudowy, panel i moduł czujnika, wydrukować i sprawdzić pasowanie. Następnie schemat i PCB w KiCadzie, DRC/ERC, prototyp PCB, punkty testowe.

### Etap 4 — produkt i komercjalizacja

- [ ] Opracować własną ilustrację i narrację oraz fizyczny wzór dla drukarni.
- [ ] Zbadać nazwę, FTO, klasyfikację prawną, bezpieczeństwo; uzyskać oferty laboratorium i drukarni.
- [ ] Zrobić pełny model kosztowy, uwzględnić wszystkie koszty i rezerwę na zwroty.
- [ ] Wykonać krótką serię techniczną, zweryfikować powtarzalność i zgodność, dopiero potem sprzedaż.

## 15. Instrukcja dla Codexa / organizacja repozytorium

Proponowana struktura (nie utworzone jeszcze artefakty implementacji):

```text
iskrobit-book/
  README.md                 # ten dokument
  assets/
    detekcja-stron-koncepcja.png
  docs/
    requirements.md
    decisions/              # ADR: detekcja, MCU, mechanika, zasilanie
    tests/                  # protokoły i wyniki
  hardware/
    bom.csv
    schematics/
    kicad/
  mechanical/
    openscad/
    stl/
  firmware/
    arduino-test/
    production/             # dopiero po wyborze MCU
  tools/                    # analiza CSV, symulacja i generowanie raportów
  content/                  # autorskie polskie treści/ilustracje
  compliance/               # wymagania i wyniki; nie deklarować zgodności bez dowodów
```

Zasady pracy:

- Nie generować od razu kompletnej książki ani PCB produkcyjnego. Pierwsze zadanie: stworzyć mały, odwracalny moduł testowy dla jednej kartki i przygotować firmware diagnostyczny Arduino.
- Wszystkie wymiary startowe oznaczać jako założenia; aktualizować po fizycznych pomiarach. Zmiany zapisywać jako ADR z przyczyną, alternatywami i wynikami testów.
- Model CAD parametryczny i dokumentowany; eksport STL jest wynikiem źródła, nie zastępuje źródła. Schemat elektryczny ma być rzeczywiście poprawny, nie wyłącznie wygenerowaną grafiką. Sprawdzić pinout, zasilanie, nieużywane wejścia, tolerancje, symulację/obliczenia i punkty testowe.
- Na początek firmware ma logować dane z Serial w CSV, umożliwiać zmianę parametrów i porównanie metod; język C/C++ (Arduino), testy logiki niezależne od hardware, narzędzie do analizy opcjonalnie Python lub .NET. Nie deklarować fizycznych testów, których nie przeprowadzono.
- Optymalizować koszty na podstawie całkowitego BOM, montażu, trwałości, a nie na podstawie jednego elementu. Nie kopiować projektu konkurenta. Nie zatwierdzać nazwy/bezpieczeństwa/patentów bez osobnych weryfikacji.

### Pierwszy prompt do Codexa

> Przeczytaj README.md i dołączoną ilustrację koncepcyjną. Projekt Iskrobit to polska, autorska, budżetowa interaktywna książka kartonowa. Zacznij od etapu 0 i 1: przygotuj strukturę repo, inwentarz/BOM i mały moduł testowy jednej kartki z wymiennymi stykami (języczek izolujący i przewodzący mostek) oraz firmware Arduino do pomiaru pojedynczego styku i fototranzystora. Zapisz założenia wymiarowe jako parametry, nie uznawaj ich za sprawdzone. Przygotuj schemat połączeń, instrukcję testu i format CSV. Nie projektuj finalnej książki ani produkcyjnego PCB przed fizycznymi wynikami. Jeśli brakuje wymiaru konkretnej części, przewiduj możliwość kalibracji lub oznacz go jako wymagający pomiaru. Koszt całkowity, trwałość i bezpieczeństwo mają pierwszeństwo. Wszystkie prototypy są przeznaczone wyłącznie dla dorosłych.

## 16. Źródła i materiały odniesienia

Ponownie sprawdzone 2026-12-07:

- [Hacky Labs – produkt, sklep UE](https://hackylabs.com/en-eu/products/computer-engineering-for-babies), [sklep USA](https://hackylabs.com/products/computer-engineering-for-babies), [katalog książek](https://hackylabs.com/en-eu/collections/books).
- [Hacky Labs – techniczny opis pięciu czujników i adaptacji do światła](https://hackylabs.com/pages/technical-details).
- [TI – SN74HC00](https://www.ti.com/product/SN74HC00).
- [Microchip – rodzina ATtiny202/204/402/404/406, zasoby i piny](https://onlinedocs.microchip.com/oxy/GUID-5A56DB3A-31E1-4F46-984F-39186535C84E-en-US-7/GUID-A4EB985D-1051-4368-8954-5312E09D1926.html).
- [Polska ustawa o prawie autorskim – tekst jednolity](https://eli.gov.pl/api/acts/DU/2022/2509/text.html), [Prawo własności przemysłowej](https://eli.gov.pl/api/acts/DU/2023/1170/text.html). Sprawdzić ewentualne późniejsze zmiany.
- [Komisja Europejska – bezpieczeństwo zabawek](https://single-market-economy.ec.europa.eu/sectors/toys/toy-safety_en), [normy zharmonizowane](https://single-market-economy.ec.europa.eu/single-market/goods/european-standards/harmonised-standards/toy-safety_en), [Rozporządzenie 2025/2509](https://eur-lex.europa.eu/eli/reg/2025/2509/oj).

Linki robocze z wcześniejszej rozmowy, wymagają aktualizacji przed zakupem lub decyzją prawną:

- [TEPT4400 – TME](https://www.tme.eu/pl/details/tept4400/fototranzystory/vishay/), [SN74HC00N – TME](https://www.tme.eu/pl/details/sn74hc00n/bramki-inwertery/texas-instruments/), [ATtiny402 – TME](https://www.tme.eu/pl/details/attiny402-ssn/rodzina-avr-8-bit/microchip-technology/), [TCRT5000 – moduł testowy](https://mikrobot.pl/pl/p/Modul-czujnika-podczerwieni-TCRT5000-LM393-z-regulacja-line-follower-950nm/891).
- [US20090026749A1](https://patents.google.com/patent/US20090026749A1/en), [US6729543B1](https://patents.google.com/patent/US6729543B1/en), [US20260011263A1](https://patents.google.com/patent/US20260011263A1/en) — przykłady do zbadania, nie wynik FTO.
- [Espacenet](https://worldwide.espacenet.com/), [UPRP](https://ewyszukiwarka.pue.uprp.gov.pl/?lng=pl), [TMview](https://www.tmdn.org/tmview/), [DesignView](https://www.tmdn.org/tmdsview-web/).

## 17. Najważniejsze decyzje i otwarte pytania

**Ustalone:** niezależny polski produkt, przewaga kosztowa, kartonowa książka w pierwszym egzemplarzu wykonana ręcznie, druk 3D dla mechaniki, 2 przyciski i LED, automatyczna detekcja, testowanie kilku metod zamiast zakupu drogich czujników od razu.

**Hipotezy preferowane:** blaszki sprężyste i języczki, Arduino jako przyrząd badawczy, docelowo tani MCU z własnym PCB, odczyt analogowy tylko jeśli okaże się wystarczająco niezawodny.

**Nieustalone:** marka i tytuł po weryfikacji, sposób grzbietu, rzeczywiste wymiary, typ detekcji, finalny MCU, odczyt zamknięcia, baterie, wiek docelowy, zakres lekcji, bezpieczeństwo, cena i koszty seryjne. Żadne testy fizyczne ani badania zgodności nie zostały jeszcze wykonane.
