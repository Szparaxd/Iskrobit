# Iskrobit P2 — schemat i uruchomienie elektroniki

Wersja robocza dla kasety 164 × 214 × 16 mm i Arduino Nano ATmega328P, 5 V, 16 MHz. Współrzędne pochodzą z [modelu v3](book-3d/v3.claude.html) i [§4 prototypu](../prototype-build.claude.md). Jeśli porównanie P1 wykaże przewagę bariery O5, [v2](book-3d/v2.claude.html) dostarcza układ kartek z językami. Potrzeba wtedy nowych uchwytów emiterów i odbiorników po przeciwnych stronach języków. W obu wariantach elektronika ma ten sam interfejs. [Dokumentacja Nano](https://docs.arduino.cc/hardware/nano/)

## Schemat połączeń

```text
USB 5 V → USB Nano     szyna +5V z pinu 5V Nano     wszystkie GND połączone

Kanał i (powtórz pięć razy, mapowanie pinów poniżej):

+5V ── 390 Ω ──►| nadajnik IR ── Ki ── D  Q_i  S ── GND
                                         G
pin D4…D8 ── 100 Ω ─────────────────────┤
                                         └── 100 kΩ ── GND

+5V ── 10 kΩ ──┬── Si ── kolektor fototranzystora NPN
               │          emiter ── GND
pin A0…A4 ─────┘          Si ── 100 kΩ ── GND  (przy odbiorniku)

D2  ── A (NO) ── GND      D3  ── B (NO) ── GND
D9  ── 560 Ω ──►| LED czerwona/żółta 5 mm ── GND
D10 ── zworka D-09 ── GND   (próbkowana po resecie)
D11 ── opcjonalny styk zamknięty przy otwartej okładce ── GND
```

- Q1–Q5 to IRLML6344TRPBF na płytce ze stopkami SOT-23 obok Nano. Zmierz dopasowanie płytki kluczy i Nano w komorze przed drukiem. Wariant do montażu przewlekanego to wskazany w [kosztorysie](p2-cost-review.codex.md) 2N7000 po sprawdzeniu spadku przy pinie 5 V i prądu emitera. Sprawdź wyprowadzenia konkretnego wykonania. Bramki mają zewnętrzne rezystory do masy, a trzy wejścia A/B/D-09 korzystają z `INPUT_PULLUP`. Rezystor 390 Ω można dać przy nadajniku, zasilając wszystkie tą samą żyłą +5 V.
- Przy szynie 5 V i założonym spadku 1,2–1,5 V emiter pobiera ok. 9–10 mA w impulsie. Dioda widoczna przy przykładowym spadku 2 V pobiera ok. 5,4 mA. Na płytce Nano i na początku listwy optycznej przewidziano po 100 nF i 10 µF pomiędzy +5 V i GND. Zmierz faktyczne 5 V, prąd, zakłócenia oraz to, czy wybrany powerbank przy wygaszonej LED utrzymuje zasilanie. Do kalibracji użyj USB z transmisją danych. W tym prototypie jednocześnie używa się tylko jednego źródła USB, a VIN pozostaje wolny.
- Para 10 kΩ/100 kΩ ustawia ciemny stan w pobliżu 930 z 1023. Odłączenie samego Si od strony kasety zwykle wyniesie ADC w okolice 1023. Granice firmware to 8 i 1005 z odrzuceniem samej granicy. To kontrola przerwy w Si lub nasycenia. Test uszkodzeń powinien objąć też GND, +5 V i każdy Ki. Przerwa na torze emitera może wyglądać jak poprawny stan optyczny.

| Kanał | Y okienka [mm] | Wejście Si | Bramka Qi | Od okna do spodu kartki [mm] |
|---|---:|---|---|---:|
| S1 od góry | 131 | A0 | D4 | 9,5 |
| S2 | 103 | A1 | D5 | 7,5 |
| S3 | 75 | A2 | D6 | 5,5 |
| S4 | 47 | A3 | D7 | 3,5 |
| S5 od dołu | 19 | A4 | D8 | 1,5 |

Budżet to 5 wejść analogowych i 9 cyfrowych pinów D2–D10 wraz ze zworką. D11 można wykorzystać jako dziesiąty pin cyfrowy po włączeniu obsługi okładki. D0/D1 służą USB/UART. Pozostają D12, D13, A5 oraz A6/A7 tylko analogowe. A4 jest zajęte, co wyklucza równoczesne użycie sprzętowego I²C. D10 można skonfigurować bez osobnej mechaniki jako dwupinową zworkę serwisową.

## Wiązki i montaż

| Odcinek od płytki Nano | Żyły | Uwagi |
|---|---:|---|
| Prawa listwa optyczna | **12** | `+5V, GND, S1, K1, S2, K2, S3, K3, S4, K4, S5, K5`. Złącze minimum 12 styków, np. 14 z dwiema rezerwami. |
| Dioda górna | **2** | `LED+` za rezystorem i oddzielny powrót GND. |
| A i B | **3** | A, B i GND, jeśli są w jednej wiązce. |
| Opcjonalny styk okładki | **2** | D11 i GND. Domyślna konfiguracja korzysta z wygaszania czasowego. |

Wspólny fragment trasy optyki i LED potrzebuje 14 żył. Kanał 4 × 3 mm z §4 trzeba sprawdzić na przymiarce przewodu z izolacją i promieniem gięcia. Typowa wstążka 14 żył o rastrze 1 mm ma ok. 14 mm szerokości. Poprowadź ją w poszerzonym, płaskim kanale albo użyj osobnych wiązek cienkich, izolowanych żył w zwymiarowanym tunelu. Złącza i odciążenie przewodów potrzebują osobnej objętości. Rozdziel powrót LED od masy fototranzystorów aż do płytki Nano. Wariant z jednym kluczem miałby 8 żył optyki i wymagałby porównania E2.5 oraz zmiany sterowania w szkicu.

**Komora Nano.** Punkt wyjścia to `x=62…88, y=4…59` od spodu, czyli 26 × 55 mm z długą osią płytki wzdłuż Y, płytka bez pionowych goldpinów. Dla płytki 18 × 45 mm pozostaje 8 mm w poprzek i 10 mm wzdłuż, przed uwzględnieniem mocowań. Przewidź osobną wnękę na wtyk i kabel USB, otwieraną pokrywę serwisową, izolację od łbów śrub oraz trasę do przełączników na dole i optyki po prawej. Zmierz wysokość płytki, lutów i pokrywy. Płytkę kluczy rozmieść obok albo w kieszeni przycisków po usunięciu z CAD elementów P3. Środkowa część kieszeni przycisków x58–92 ma tylko 34 mm szerokości i 36 mm głębokości. [Wymiary Seeeduino Nano i wyprowadzenia](https://wiki.seeedstudio.com/Seeeduino-Nano/)

**Listwa.** T-IR proponuję zacząć od surowego TCRT5000 zweryfikowanego w P1, z krótszym bokiem 5,8 mm w poprzek listwy i dłuższym 10,2 mm wzdłuż. Obudowa ma ok. 7 mm wysokości. Przy oknie na z≈14,5 i zerowym cofnięciu czoła maksymalne z powierzchni pod korpusem to ok. 7,5 mm przed dolutowaniem nóżek i ustaleniem luzu. W obu HTML płyta optyki kończy się na z=12,5 mm, a niskie bryły pokazują zamysł SMD. Wersja THT potrzebuje niższego wspornika i sprawdzenia obu soczewek przez okno 5 × 8 mm. Odległość 1,5–9,5 mm dotyczy okna. Cofnięcie obudowy, okleina i ugięcie kartki zmieniają właściwą odległość roboczą. W danych Vishay szczyt czułości TCRT5000 jest w okolicy 2,5 mm. Wymienna para 3 mm TSAL4400 + TEFT4300 daje kontrolę nad geometrią i przegrodą oraz obsługuje O5. Ostateczny wybór zależy od pomiarów separacji przy wszystkich pięciu odległościach, różnych wydrukach, świetle i ruchu. [TCRT5000](https://www.vishay.com/docs/83760/tcrt5000.pdf), [TSAL4400](https://www.vishay.com/docs/81006/tsal4400.pdf), [TEFT4300](https://www.vishay.com/docs/81549/teft4300.pdf)

**Przycisk B.** W v3 czubek nakładki jest na z=22 mm, czyli na spodzie drugiej kartki bez otworu B przy jej nominalnym położeniu. Przymierz skok TACT i blok z klejem w ruchu. Jeśli kartka dotyka B lub na nim osiada, obniż nakładkę albo zapewnij jej luz w każdej kartce. WIRE i NOT ignorują B w logice.

## Firmware i kalibracja

Otwórz [szkic](../firmware/codex/p2_book/p2_book.ino) z katalogu `p2_book`. Arduino wymaga zgodności nazwy pliku `.ino` z katalogiem. W monitorze USB wybierz 115200 baud. Dla każdego kanału układ wykonuje w kolejności `OFF1 → ON → OFF2`. Akwizycja odrzuca pierwszy odczyt po zmianie wejścia ADC i czeka po 200 µs po włączeniu i wyłączeniu emitera. Tylko jeden emiter pracuje naraz. Sygnał to `Δ = zaokrąglone (OFF1 + OFF2) / 2 − ON`. CSV zawiera odczyty surowe, maski `usable`, `known`, `covered`, pozycję 0–6 i LED. Najmłodszy bit w maskach to S1.

1. Zapisz CSV z opisem rzeczywistej pozycji dla wszystkich 6 pozycji przy świetle pokojowym i jasnym świetle z boku. Po próbach sprawdź też zamknięcie i otwarcie książki. Użyj gotowych okien, oklejonych stron i dyfuzora. Dla kanału i podziel próbki wg warunku `zakryty ⇔ pozycja ≤ i`. Obserwuj nasycenia i zmianę OFF1/OFF2, zanim zaczniesz dobierać progi.
2. W [konfiguracji](../firmware/codex/p2_book/p2_config.codex.h) ustaw `CoverIncreasesDelta` na `true` dla odbicia lub `false` dla bariery. Dla każdego kanału znajdź największą wartość klasy o niższym Δ i najmniejszą klasy o wyższym Δ. Umieść dwa progi wewnątrz zachowanego odstępu. Przykład wyłącznie ilustracyjny: niższa klasa ≤22, wyższa ≥48, progi `{29, 41}`. Wartość pomiędzy progami zachowuje stan, o ile kanał już go rozpoznał. Równy zapis `{0, 0}` oznacza kanał bez kalibracji i blokuje świecenie. Pierwsze ustawienie dopuszczalnego dryfu OFF wynosi 12 jednostek ADC na kanał.
3. Powtórz z nowym zbiorem odczytów, mierząc czas od ustania ruchu. Jeśli klasy się pokrywają, skoryguj okno, separację lub oświetlenie i powtórz pomiar. Dla E2.5 obserwuj sąsiednie wejścia Si oscyloskopem lub przez dodatkowy odczyt ADC synchronizowany z kluczem badanego emitera. Log fabryczny podaje odczyt kanału z własnym emiterem. Próbę ze wspólnym kluczem wykonaj osobnym przebiegiem ze sterowaniem równoczesnym i w tych samych warunkach.

Dozwolone kody S1…S5 to `11111 → WIRE`, `01111 → NOT`, `00111 → AND`, `00011 → OR`, `00001 → XOR`, `00000 → LATCH`. Inny kod, kanał bez rozpoznanego stanu lub początek nowej pozycji wygasza LED. Cztery zgodne skany obejmujące ≥60 ms zatwierdzają pozycję. Ramka powstaje co 20 ms, więc budżet od uzyskania poprawnej optyki w stanie ustalonym wynosi nominalnie ≤80 ms plus kilka ms akwizycji. Przerwa pomiędzy skanami >40 ms rozpoczyna filtr od nowa. Wynik <200 ms wymaga pomiaru na P2, łącznie z optyką i ruchem.

Przyciski stabilizują się jako para przez 20 ms. Wejście w LATCH gasi LED i uzbraja pamięć po zwolnieniu obu przycisków. A ustawia, B zeruje, `00` zachowuje stan, wspólne `11` zachowuje stan przy otwartej zworce D10 i zeruje przy D10–GND. Tryb zworki wczytuje się przy restarcie. Jeśli pojedyncze wejście ustabilizuje się przed drugim, jego zmiana następuje przed `11`. D-09 pozostaje otwarta. Po 60 s bez zmiany zaakceptowanej strony lub zmiany wejść LED się wygasza. Przytrzymanie przycisku nie przedłuża czasu. Wygaszenie zachowuje pamięć LATCH, ale utrata pozycji lub zamknięcie wykryte przez opcjonalny styk ją zeruje. Przy domyślnym braku styku zamknięta książka może wyglądać dla optyki jak pozycja 1.

## Weryfikacja

- [Testy PC wspólnego modułu C++](../tests/codex/p2-book.codex.cpp) przeszły pod MSVC z `/W4 /WX`. Obejmują wszystkie 32 maski, tablice pięciu bramek, pomiar różnicowy, histerezę i oba kierunki optyki, opóźnienie i utratę skanu, przepełnienie licznika, oba tryby LATCH, drgania wejścia i wygaszanie.
- Arduino CLI z rdzeniem AVR 1.8.8 skompilował szkic dla `arduino:avr:nano:cpu=atmega328` i `arduino:avr:nano:cpu=atmega328old`. Oba profile zajmują 4102 B Flash i 309 B pamięci globalnej RAM. Dla Seeeduino Nano sprawdź profil i bootloader zalecane dla konkretnej płytki przy wgrywaniu.
- W osobnej kopii skompilowałem konfigurację O5 z aktywnym stykiem okładki i przykładowymi progami. Testy PC wcześniejszego stanowiska P1 również przeszły.
- Pomiary na fizycznej książce pozostają do wykonania. Progi i czasy mechaniki trzeba zebrać z P2, a model komory, maskę optyczną, prowadzenie wiązek i skok przycisków zweryfikować przymiarką.
