# Architektura produktu — Claude

Wersja 0.1, 2026-12-07. Znaczniki: patrz `analysis.claude.md`. To propozycja do decyzji użytkownika, nie decyzja.

## 1. Architektura w jednym zdaniu

**Książka kartonowa z językami indeksowymi + jeden moduł elektroniczny w tylnej okładce (MCU, 5 odbiciowych czujników IR pod językami, 2 przyciski, 1 LED, 2–3 × AAA), bez przewodów i metalu w kartkach, bez wyłącznika (auto-uśpienie).**

```text
  +-------------------- moduł (jedna płytka PCB, montaż SMT) ---------------------+
  |                                                                               |
  |  2-3 x AAA --[P-MOSFET ochrona polaryzacji]--+-- VCC (bez stabilizatora)      |
  |                                              |                                |
  |   [A]--+                                     |                                |
  |   [B]--+--> GPIO (pull-up, wybudzenie) ---> MCU <--- ADC x5 <-- PT1..PT5       |
  |                                              |                    ^           |
  |   LED <-- GPIO (rezystor)               GPIO-+--> tranzystor --> IR1..IR5     |
  |                                              |   (impulsy ~100 us)            |
  |   pola testowe: VCC, GND, SWIO/UPDI, TX      |                                |
  +-------------------------------------------------------------------------------+
            ^ okienka czujników pod językami kartek 1..5
```

## 2. Bloki i decyzje

| Blok | Propozycja | Alternatywa | Uzasadnienie / szczegóły |
|---|---|---|---|
| Detekcja strony | T-IR: języki indeksowe + 5 × (dioda IR + fototranzystor), pomiar różnicowy ON−OFF | H-amb (otwory + pasywne fototranzystory, jak u konkurenta) | `page-detection.claude.md` — ranking |
| Logika | MCU (tablice prawdy w firmware) | bramki 74HC | `analysis.claude.md` Z3, `electronics.claude.md` §2 |
| MCU | PY32F002A (propozycja), zapasowo ATtiny404; CH32V003 tylko przy 3 × AAA | ATtiny402 tylko przy wariancie stykowym z siecią R | `electronics.claude.md` §3 |
| Zasilanie | 2 × AAA bez przetwornicy; LED czerwona/pomarańczowa | 3 × AAA (więcej zapasu dla LED innych kolorów) | `electronics.claude.md` §5 |
| Włącznik | brak — auto-uśpienie po bezczynności, wybudzenie przyciskiem | suwak | mniej części i brak „zostawionej włączonej” książki |
| Czujnik okładki | brak w wersji bazowej (pozycja 1 = WIRE), ale **zarezerwowany pin i pole na PCB** | 6. kanał pod językiem okładki | `analysis.claude.md` Z1; kompromis po recenzji Codexa |
| Mechanika | moduł w kasecie w kieszeni tylnej okładki (jak książki dźwiękowe) | obudowa 3D / wtrysk | `mechanics.claude.md` §2.2 |
| Programowanie | pola testowe na PCB, programowanie igłami przy teście końcowym | programowanie przez producenta PCBA | koszt i czas — do RFQ |

## 3. Logika działania (firmware, wymagania)

1. **Odczyt strony:** co 50 ms (20 Hz) w trybie aktywnym: pomiar ADC z IR wyłączonymi, impuls IR ~100 µs, pomiar z IR włączonymi, różnica = sygnał odbicia. Próg z histerezą osobno dla każdego kanału.
2. **Dekodowanie:** stan jest poprawny, jeśli kartki obecne nad panelem tworzą sufiks (obecne i..5, nieobecne 1..i-1). Pozycja = liczba nieobecnych + 1. Nowa pozycja przyjmowana po 2–3 kolejnych zgodnych ramkach (100–150 ms przy 20 Hz). Stan niespójny lub zmienny → poprzednia strona najwyżej do wyczerpania budżetu 200 ms, potem LED wygaszona do stabilizacji (korekta za Codexem: wcześniejsze 300/500 ms przekraczały cel 200 ms).
3. **Funkcje:** tablice prawdy WIRE/NOT/AND/OR/XOR, LATCH z priorytetem (decyzja D-09: co przy A i B jednocześnie). Wejście w pozycję zeruje LATCH.
4. **Energia:** po T_idle (propozycja 90 s) bez naciśnięcia i bez zmiany strony → LED off, IR off, uśpienie głębokie; wybudzenie zmianą stanu A lub B. Po wybudzeniu: odczyt strony, następnie normalna praca.
5. **Bezpieczny stan:** błąd / niskie napięcie → LED wygaszona i brak pozycji (bez pracy „bez IR” — w ciemności dawałaby fałszywe odczyty); opcjonalnie 3 krótkie mignięcia przy wybudzeniu jako sygnał „wymień baterie”.
6. **Okładka (kompromis z Codexem):** na PCB zarezerwować pin i pole na czujnik okładki (element nie montowany w wersji bazowej). Decyzja o montażu po próbie „zamknięcie w NOT / otwarcie bez przycisku / zmiana kartki po uśpieniu”.

Konsekwencja do akceptacji: na stronie NOT dioda zgaśnie po T_idle mimo braku naciśnięcia. Dziecko naciśnie przycisk → książka się budzi. **[DO DECYZJI D-07]**

## 4. Dlaczego ta architektura (wobec priorytetów użytkownika)

| Priorytet | Jak spełniony |
|---|---|
| 1. Bezpieczeństwo | Brak metalu, przewodów i folii w kartkach; brak magnesów i baterii pastylkowych; elektronika w zamkniętej kasecie; IR niskiej mocy, impulsowo |
| 2. Niski koszt seryjny | Jedna płytka montowana maszynowo; czujniki to elementy SMD za grosze; drukarnia robi tylko wykrój języków; montaż końcowy kilka operacji |
| 3. Niezawodność | Brak styków mechanicznych w detekcji; tożsamość każdej kartki (diagnostyka); pomiar różnicowy odporny na światło otoczenia w zakresie do weryfikacji |
| 4. Prostota montażu | Moduł = kaseta + PCB + baterie; brak regulacji i kalibracji ręcznej (kalibracja progów w firmware) |
| 5. Pobór energii | Uśpienie µA, impulsowy IR (średnio < 50 µA w trybie aktywnym na czujniki — `electronics.claude.md` §6) |
| 6. Wartość edukacyjna | Języki indeksowe z ikoną funkcji (WIRE/NOT/…) jako nawigacja; tablice prawdy |
| 7. Estetyka | Brak otworów w ilustracjach (otwory są opcjonalne), duże przyciski |
| 8. Skalowanie | Ścieżka „książka dźwiękowa” — znany łańcuch dostaw moduł + drukarnia |

## 5. Główne niepewności tej architektury

1. **[HIPOTEZA]** Odbiciowy IR rozróżni język na 0–10 mm od braku języka przy silnym świetle — E1.1/E1.2.
2. **[HIPOTEZA]** Drukarnia wykona języki indeksowe w wymaganej tolerancji i wytrzymałości — RFQ.
3. **[HIPOTEZA]** Dłoń lub palec nad okienkiem przewróconej kartki da odbicie jak język i może dać **poprawny, ale fałszywy** odczyt niższej pozycji (np. dłoń nad slotem 2 przy pozycji 3 → odczyt „pozycja 2”). Ani filtr spójności, ani filtr czasowy tego nie wykryją. Obrona: próg odległości (dłoń ≥ kilka cm daje słabsze odbicie niż język na 0–10 mm), okienka w zagłębieniu lub rynna (wariant O5 Codexa). Do zmierzenia w E2.5. Ten sam problem ma wariant otworowy (palec w otworze).
4. Koszt kasety modułu w małych seriach (100–1000) bez formy wtryskowej.
