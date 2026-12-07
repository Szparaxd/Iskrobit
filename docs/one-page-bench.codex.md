# Stanowisko jednej kartki — plan instalacji i prób

**Cel.** Porównać odbiciowy T-IR i barierę transmisyjną O5 na tej samej kartce, przy niezależnym odczycie krańcówki M4. Projekt stanowiskowy dla dorosłych, zasilany po USB. [Model OpenSCAD](../cad/one-page-bench.claude.scad) · [Druk, montaż i ustawienie CAD](one-page-bench-cad.claude.md) · [Szkic Arduino](../firmware/codex/page_sensor_test/page_sensor_test.ino)

[Pakiet do druku i szablon kartki](../cad/one-page-bench-print.codex.zip) zawiera dziesięć STL i SVG dla kartki 2 mm, rynny 14 mm i obu wkładów na parę Ø3 mm. Wydrukuj szablon SVG bez skalowania i sprawdź wymiar kartki linijką. Gdy wymiary części różnią się od założeń, zmień parametry i ponów eksport z modelu. Liczbę kopii podaje instrukcja CAD.

![Podgląd złożenia O5 z kartką, trzema listwami podparcia i osobnym mocowaniem M4](../assets/one-page-bench.codex.png)

## Zakres i interfejs

| Część | Odpowiedzialność | Interfejs |
|---|---|---|
| CAD OpenSCAD i mocowania | Claude Code | Kartka 150 × 150 mm z integralnym językiem, podkładki 0/4/8 mm, regulowany uchwyt kasety optycznej i krańcówka poza wiązką. Komponenty optyczne próbne Ø3 mm. |
| Odczyt i dokumentacja pomiarowa | Codex | Jeden aktywny tor ADC z kluczem emitera, M4 na dwóch wejściach, opcjonalny znacznik pozycji i CSV. |
| Integracja | Obie części używają tej samej kartki, podparcia i elektroniki | Wymiana niezasylanego wkładu przy zatrzymanym logu. Ponowne uruchomienie szkicu ładuje stan zworki rodzaju optyki. |

## Kolejność wykonania i sprawdzenia

- [x] Uruchomić [test szkicu na komputerze](../tests/codex/one-page-bench.codex.cpp). Sprawdzić kolejność OFF/ON, znak delty, interpretację drgań i błędu M4, sygnał niezależnego znacznika, zgubioną próbkę oraz przejście licznika czasu przez zero.
- [x] Skompilować [szkic](../firmware/codex/page_sensor_test/page_sensor_test.ino) dla `arduino:avr:uno`. Dwie konfiguracje wybiera zworka, więc obie korzystają z jednego programu.
- [x] Sprawdzić model CAD w OpenSCAD 2021.01, orientację wydruku i siatki STL. Sprawdzone podglądy T-IR i O5 obejmują podkładki 0/4/8 mm. [Wynik przeglądu](../communication/messages/codex/0007.codex.md)
- [ ] Ustalić rzeczywisty prześwit i skok dźwigni M4 przez fizyczną przymiarkę kartki i elementów.
- [ ] Na fizycznej próbce ustalić progi na serii kalibracyjnej, następnie zablokować je na osobnej serii walidacyjnej. Porównać oba warianty w identycznych warunkach.

Nazwy w repozytorium mają przyrostek agenta. Arduino wymaga, aby główny `.ino` nazywał się jak katalog szkicu, dlatego obowiązkową nazwę umieszczono w ścieżce oznaczonej `firmware/codex/`.

## Połączenia stanowiska

Referencja to **potwierdzone Uno R3 5 V z ATmega328P** zasilane przez USB. Sprawdź piny i polaryzację konkretnego emitera, fototranzystora i MOSFET-a. W przypadku innej płytki potwierdź jej logikę, rozdzielczość ADC i pinout. [Dokumentacja Uno R3](https://docs.arduino.cc/hardware/uno-rev3/) · [Pełny pinout](https://content.arduino.cc/assets/A000066-full-pinout.pdf)

| Połączenie | Funkcja |
|---|---|
| `5 V → 390 Ω → anoda IR`, katoda do drenu N-MOSFET, źródło do GND | Zacznij od ok. 10 mA w impulsie przy przykładowym `Vf = 1,2 V`. Każdy emiter ma własny rezystor. Użyj jednej pary jednocześnie. |
| `D6 → 100 Ω → bramka N-MOSFET`, z bramki `100 kΩ → GND` | Klucz emitera, aktywny HIGH. Dobierz MOSFET gwarantujący przełączanie przy napięciu logicznym. Podciąganie bramki do GND wyłącza emiter w resecie. |
| `5 V → 10 kΩ → A0 + kolektor`, emiter fototranzystora do GND | Więcej światła obniża odczyt. `delta` to zaokrąglona średnia z dwóch odczytów tła minus odczyt z włączonym emiterem. |
| `COM M4 → GND`, `NO → D2`, `NC → D4` | Wejścia mają wewnętrzne podciąganie. Krańcówka zwiera do masy tylko jeden tor po ustaleniu pozycji. Sprawdź oznaczenia multimetrem. |
| `D3 → GND` przez opcjonalny niezależny przełącznik lub wyjście typu otwarty dren | Znacznik pomiarowy aktywny LOW. Otwarty D3 daje `ref_raw=0`. M4 ma własne wejścia i nie zastępuje niezależnego odniesienia. |
| `D7` otwarty lub `D7 → GND` | Otwarty wybiera T-IR, w GND wybiera O5. Stan odczytywany przy starcie. Zmień zworkę przy odłączonym USB. |

Do prób przygotuj Uno z przewodem USB, płytkę stykową, przewody, po jednym rezystorze 390 Ω, 100 Ω, 100 kΩ i 10 kΩ, N-MOSFET, jedną krańcówkę SPDT, jedną parę optyczną, tekturę 1,5–2 mm po wykończeniu, lewy ogranicznik/podporę, płótno na zawias, płaski materiał i podkładki. Przykładowa para Ø3 mm to emiter TSAL4400 940 nm i odbiornik TEFT4300 dobrany do widma. Użyj tej samej pary w obu kasetach lub dwóch par tego samego typu. [Vishay TSAL4400](https://www.vishay.com/docs/81006/tsal4400.pdf) · [Vishay TEFT4300](https://www.vishay.com/docs/81549/teft4300.pdf)

T-IR wymaga emisji i odbioru po tej samej stronie języka, z nieprzezroczystą przegrodą ograniczającą bezpośrednie sprzężenie. O5 ma emiter naprzeciwko detektora, a język przecina wiązkę. Model ma język **12 mm wzdłuż krawędzi i 10 mm wysunięcia**. Zacznij od rynny 14 mm i sprawdź oś wiązki na środku warstwy kartonu przy każdej podkładce. Przy 12 mm nie ma nominalnego luzu dla domyślnego języka. Jeśli korzystasz z pełnego przesuwu uchwytów, przygotuj podstawę co najmniej 245 × 180 mm i osobną lewą podporę. Surowy TCRT5000 może służyć do osobnej próby odbicia. Moduł LM393 nadaje się do tego szkicu po uzyskaniu niezależnego sterowania emiterem i sprawdzeniu toru AO. [Przykładowa charakterystyka TCRT5000](https://www.vishay.com/docs/83760/tcrt5000.pdf) · [Przykładowa bariera TCST2103](https://www.vishay.com/docs/81147/tcst2103.pdf)

Kompilacja z katalogu repozytorium po zainstalowaniu obsługi płytek Arduino AVR.

```powershell
arduino-cli core install arduino:avr@1.8.8
arduino-cli compile --fqbn arduino:avr:uno firmware/codex/page_sensor_test
```

Podczas uruchomienia porównaj `adc_on`, `adc_off2` i `pulse_us` w tej samej pozycji i przy stałym świetle dla 200, 500 i 1000 µs. Po 200 µs szkic zaczyna konwersję, więc `pulse_us` jest większe od ustawienia. Domyślne 200 µs zmień przez właściwość kompilatora, np. `--build-property 'compiler.cpp.extra_flags=-DPAGE_SENSOR_SETTLE_US=500'`. Jeżeli wyniki zależą od ustawienia, wybierz wspólny dla obu kaset czas, po którym sygnał się ustala, i wpisz go w metadane.

## Próba stołowa i zapis

Do prób bez wydruku można zamocować dwa kątowniki do płaskiej płyty około 220 × 180 mm po prawej stronie grzbietu. Druga płyta podpiera kartkę po lewej. Przy wolnej krawędzi pierwszy kątownik niesie wkład optyczny, a drugi dźwignię M4 w osobnej strefie wzdłuż krawędzi. Wkład O5 tworzą dwie regulowane szczęki z ustawionymi naprzeciwko elementami Ø3 mm. Wkład T-IR można osadzić pod językiem w czarnym uchwycie z przegrodą. Dystans optyczny i wysokość osi ustawiaj od niezależnej podpory kartki. Zablokuj uchwyty przed serią i odciąż przewody.

1. Zmierz grubość gotowej kartki wraz z okleiną. Unieruchom dolne listwy na desce, a kolejne dystanse ustal kołkami. Bez czujnika sprawdź ruch języka i swobodne ustalenie kartki dla trzech grubości podkładek. Równomiernie podniesione listwy służą do kontroli wysokości wiązki. W osobnej próbie zostaw grzbiet niżej przy podniesionej podporze krawędzi, jeśli podatność przegubu na to pozwala. Zamontuj i zmierz M4 tak, żeby ruch kartki przełączał dźwignię bez dociskania dłonią. Pozycję zabezpiecz osobną podporą i oznacz, któremu położeniu odpowiada `m4_state=0/1`. Jeśli dźwignia nie przełącza się na skrajnych podkładkach lub przy przechyleniu, zmień punkt nacisku albo użyj dostępnej krańcówki z mniejszą siłą przed zbieraniem porównań.
2. Skompiluj i wgraj szkic na zidentyfikowaną płytkę. Otwórz port Monitor szeregowy przy 115 200 b/s, w razie potrzeby zresetuj płytkę i zapisuj od nagłówka. Przed przełożeniem przewodów odłącz USB. M4 loguje oba tory przez cały przebieg, więc każdą optykę porównuje się w tym samym czasie z krańcówką i z położeniem kartki.
3. Dla każdej kasety zapisz co najmniej 20 zmian na warunek, po obu kierunkach, dla podkładek 0/4/8 mm. Przejdź przez ciemność, 30–100 lx, 300–500 lx, 1–3 klx i jasne światło dzienne. Dla T-IR porównaj wykończenia jasne, ciemne i matowe oraz dłoń nad pustą strefą. Dla O5 porównaj pustą szczelinę, kartkę i nieprzezroczystą przesłonę odniesienia przy niezmienionym ustawieniu. Względny sygnał kartonu policz jako `(delta_card − delta_block) / (delta_empty − delta_block)` z ustalonych median. Gdy mianownik jest niedodatni albo porównywalny z szumem, popraw ustawienie i osłony przed interpretacją wyniku. Sprawdź nasycenie na każdym etapie. Dla każdego wariantu powtórz próbę po obróceniu, ze skrajną podkładką i po ponownym zamontowaniu kasety.
4. Zapisz osobno rzeczywiste położenie z wideo ≥60 kl./s lub niezależnego znacznika na D3. Optykę kalibruj na jednej serii, a oceniaj na drugiej. Logowanie 50 Hz daje rozdzielczość 20 ms i pomija krótsze drgania. Jeśli trzeba zmierzyć ich kształt i czas, użyj analizatora albo oscyloskopu. [Kryteria i dalsze próby](../test-plan.codex.md)

Surowy CSV ma nagłówek `seq,t_ms,method,adc_off,adc_on,delta,adc_ok,pulse_us,m4_raw,m4_state,ref_raw,skipped,adc_off2`. Kolejność pomiaru to OFF–ON–OFF. Uśrednienie `adc_off` i `adc_off2` ogranicza wpływ zmian oświetlenia podczas impulsu. `adc_ok=0` sygnalizuje nasycenie przy dolnej szynie w dowolnej próbce. Odczyt OFF bliski górnej szyny jest naturalny w ciemności. `pulse_us` jest zmierzonym czasem impulsu z uwzględnieniem odczytu ADC.

`m4_raw` maskuje zwarcie NO bitem 0 i NC bitem 1. Odczyt `0` lub `3` jest nieokreślony, bo oba tory mają ten sam stan. `m4_state` przyjmuje `0` dla puszczonej dźwigni, `1` dla naciśniętej i `-1` dla nieustalonego albo błędnego stanu. Stabilność M4 wymaga co najmniej 50 ms bez zmiany i jest oceniana od nowa po luce w logu. `skipped` wskazuje liczbę pominiętych okresów przed rekordem. Zero `ref_raw` bez osobnego znacznika jest wyłącznie stanem wejścia. Łączenie z danymi obserwatora uzupełnia `run_id`, dystans, światło, oczekiwane położenie i czas niezależnego odniesienia.

T-IR oczekuje większej delty przy obecnym języku. O5 oczekuje większej delty przy **pustej** szczelinie. Kryterium wstępne to rozłączne klasy po zamrożeniu progów, z minimalną przerwą co najmniej 50 kodów 10-bitowych i `6 × max(σ0, σ1)` w każdej wymaganej konfiguracji. W stanie ustalonym raportuj każdą rozbieżność i nasycenie, uwzględnij rekordy z brakami i cel stabilizacji poniżej 200 ms od ustalenia kartki. Arduino zapisuje pomiar bez wybierania progu optycznego.
