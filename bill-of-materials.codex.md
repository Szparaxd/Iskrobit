# Inwentarz, BOM i lista zakupów

## Stan wyposażenia

Inwentaryzacja jest oparta na deklaracji z [README wejściowego](README.md) i sprawdzonym katalogu. Zawartość fizyczna i stan części będą odnotowane po otwarciu zestawów. Opis podobnego kompletu z ogłoszenia nie identyfikuje drugiego zestawu właściciela.

| Składnik | Stan i ilość | Co spisać do T0 |
|---|---|---|
| Bambu Lab P1S i AMS | Dostępne według README po 1 zestawie | Dysza, filament, stan i rzeczywista tolerancja wydruku w danej osi. |
| Forbot „Budowa robota” | Zadeklarowano 1 zestaw. Katalog zawiera podwozie, shield MSX, koszyk 6 × AA oraz czujniki optyczne i mechaniczne | SKU/wersja shielda, luźne elementy, oznaczenie i liczba czujników, rzeczywiste parametry. Koszyk 6 × AA nie jest zasilaniem bezpośrednim toru 3–5 V. |
| Podstawowy zestaw Arduino | Zadeklarowano 1 zestaw. Model i stan płytki nieustalone | Model, napięcie GPIO, typ USB, przewód danych, odczyt portu i pierwszy test D2/A0. Płytki Uno szukać w tym komplecie lub osobno. |
| Mikroprzełączniki z dźwignią | W README przewidywane 2 szt. | Model, test COM/NO/NC, skok, siła i karta minimalnego obciążenia. |
| TACT, LED, płytka stykowa i przewody | Prawdopodobnie dostępne, ilość nieznana | Min. 2 TACT, 1 czerwona LED, 1 płytka, 8 przewodów do pierwszej serii. Rozpoznać połączone pary pinów TACT. |
| Pasywne | Prawdopodobnie są 220 Ω, 1 kΩ i 10 kΩ, inne niezweryfikowane | Zmierzyć 10 kΩ, 47 kΩ, 100 kΩ, 22 kΩ, 390 Ω, 560 Ω i spisać 100 nF. Rozróżnić wartości potrzebne teraz od potrzebnych dopiero dla ADC i IR. |
| Optyka luźna | Czujniki w zestawie są prawdopodobne, typy nieustalone | Odróżnić LDR, fototranzystor widzialny, parę IR i moduł z LM393. Zrobić zdjęcie oznaczeń, sprawdzić pinout i źródło zgodności części, jeśli rozważana jest do serii. |
| Narzędzia i materiały warsztatowe | Brak potwierdzenia | Multimetr z pomiarem rezystancji, suwmiarka, linijka, zaciski, nożyk i mata, prosty pomiar siły 0–10 N, płótno, tektura, klej. Lutownica i analizator przydatne, ale podstawowy styk można zbadać zaciskami i logiem. |

Katalog podstawowej wersji Forbot wyraźnie wyłącza moduł Arduino Uno. Nie używać koszyka zestawu jako dowodu posiadania właściwego zasilania niskonapięciowego. [Karta zestawu Botland](https://botland.com.pl/zestawy-i-kursy-forbot/7868-forbot-zestaw-do-budowy-robota-kurs-on-line-5903351240130.html).

## Ilości zużywane na stanowisko

| Wspólne | Ilość |
|---|---:|
| Arduino z USB, breadboard, przewody | 1 + 1 + 8–12 |
| Podstawa i lewa podpora, tektura i próbki | 1 komplet, co najmniej 2 kartki 150 × 150 mm |
| Płótno 30–40 mm, klej, podkładki i wspólne mocowanie kasety | około 0,3 m, około 5–10 g, 0/4/8 mm, 1 komplet |
| Rezystory 10 kΩ, 47 kΩ | po 2–3 szt. |
| M4 kontrola | 1 krańcówka + zacisk, 1 rezerwa jeśli jest |
| M3 kontrola | 1 TACT + 1 zespół dźwigni i ogranicznika |
| M1 odkładany języczek | 1 blaszka CuSn6, 1 pole stałe, 1 uwięziony zacisk, 2 języczki próbne |
| M2 płaski mostek | 2 pola stałe, 1 mostek z folii, 1 podparcie podatne, 2 języczki |
| O2 i O5 optyka | O2 jeden TEPT4400 i czarna przesłona. O5 jedna para IR, rezystor 390 Ω na start, klucz, 100 Ω i 100 kΩ, 1 nieprzezroczysta przesłona. |

## Zakupy wyłącznie warunkowe

| Kiedy brakuje | Co wystarczy | Powód |
|---|---|---|
| Do T1/T2 brak odpowiedniej tektury i zawiasu | 2–3 arkusze A4 1 mm, krótki odcinek taśmy płóciennej lub zużyta tkanina bawełniana, jedno małe opakowanie kleju | W A4 210 × 297 mm mieści się jeden pełny format 150 × 150 mm, więc dwuwarstwowa pełna kartka wymaga 2 arkuszy. Reszta służy na podkładki i pasek. Należy zmierzyć gotową grubość. |
| Brak zapasu blaszki dla M1 | 1 próbka sprężynowego CuSn6, początkowo `0,15 mm`. `0,20 mm` jako drugi punkt. | Selekcja po sile, starzeniu i geometrii. Cienka taśma miedziana nie pełni funkcji sprężyny. |
| Brak przewodnika dla M2 | 1 krótki odcinek folii lub rolka o praktycznej szerokości, jeśli nie ma odcinka. 5 mm wystarcza do pierwszej próby z płaskim mostkiem, jeśli pokrywa zaplanowane pola. W przypadku elektrycznego łączenia przez warstwę kleju uzyskać wprost deklarację przewodzenia kleju. | Przewodzenie samej folii wystarcza, jeśli dwa styki dotykają tej samej odsłoniętej strony. Sprawdzić rezystancję i odrywanie po cyklach. |
| Brak znanego czujnika optycznego | 1–2 TEPT4400 do O2. Opcjonalnie 1 zestaw pary IR do O5 albo 1 TCRT5000 do O3 | Pięć TEPT4400 i pięć modułów mają sens dopiero po dodatnim wyniku próby jednego kanału. |
| Brak rezystorów do próby | Po kilka 10 kΩ/47 kΩ do pierwszych kaset. Do dokładnego porównania ADC dopiero 1–2 szt. 22 kΩ i 5–10 szt. 100 kΩ 1% | Wcześniejszy pakiet po 10 szt. 22 kΩ i 100 kΩ nie jest potrzebny do cyfrowego startu. |
| Brak płytki, miernika lub przewodu danych | Zweryfikowany warsztatowy zamiennik lub wypożyczenie. Po testowym odczycie rozważyć zakup jednego egzemplarza | Powtarzalny odczyt ważniejszy od zgodności z roboczą marką płytki. |

Lista odłożona do wyników pierwszych prób obejmuje zapasowe SPDT, pogo piny, komplet układów HC, zapas modułów IR, programator UPDI i elementy zasilania finalnego. Branżowa dokumentacja kleju, laminatu i materiałów obudowy wymaga ważniejszych kryteriów w produkcie niż w ręcznym przyrządzie. [Cennik referencyjny z datą i progami ilości](cost-estimation.codex.md).
