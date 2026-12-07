# Plan kolejnych iteracji

| Etap | Zakres | Warunek następnego kroku |
|---|---|---|
| 0 · Inwentarz | Spisać oznaczenia i ilości, zidentyfikować Arduino i prądy styków, przygotować narzędzia. Uruchomić surowe logowanie USB. | [T0](test-plan.codex.md) zaliczony, potrzeby zakupowe ograniczone do braków w próbie. |
| 1A · Jedna kartka | Złożyć badawczą podstawę, zmierzyć tor, użyć M4 jako kontroli. Porównać M1, M2 i M3 na wspólnej geometrii, logować opory i wszystkie zdarzenia. | T1–T3. Rozróżniona wada stanowiska i wada kasety. Zebrane czasy montażu. |
| 1B · Jedna kartka, alternatywy | Sprawdzić O5 na zamiennym uchwycie, O2 na dostępnym fototranzystorze, a przy dostępnych częściach O1/O3. Dwa wybrane warianty poddać postojowi i wilgoci. | T4–T5. Wstępny wybór dwóch wariantów. Gdy odpada geometria w jednej strefie, zmienić strefę i ponowić próbę jednej kartki. |
| 2A · Trzy kartki | Rzeczywisty grzbiet i zmienny stos, próba okładki i montażu. Uzupełnić analizę kosztów z pomiarem czasu. | T7, aktualizacja rankingu i decyzja o rozszerzeniu do pięciu kartek. |
| 2B · Pięć kartek | Po zatwierdzeniu zakresu sześć rozkładówek w przyrządzie. Niezależne maski GPIO, test błędnych masek, porównanie ADC i energii. | T8–T10, parametry toru detekcji i wybór zasilania oraz wstępnej architektury. |
| 3 · Prototyp inżynierski | Zmierzone interfejsy, własny CAD i schemat PCB, próby ergonomii z dorosłymi i partia techniczna. Rozpocząć dobór materiałów z dokumentacją dostawców. | Zmierzona niezawodność, materiały i uzysk, aktualne oferty drukarni oraz uzgodniony plan laboratorium. |
| 4 · Przygotowanie produkcji | Własna treść i grafika, priorytetowe dowody bezpieczeństwa, ocena zgodności i FTO, kalkulacja sprzedaży. | Akceptacja użytkownika i wymagane dowody przed decyzją o uruchomieniu serii. |

Po każdej sesji dodać wyniki powiązane z T0–T10, wersją elementów i plikiem z danymi. Gdy test obala hipotezę, zaktualizować [rankingi](page-detection.codex.md), [koszty](cost-estimation.codex.md) i [decyzje](decisions.codex.md). Fazy współpracy w [protokole komunikacji](README.codex.md#komunikacja-codex-i-claude-code) są odrębne od etapów budowy. Faza 2 współpracy wymaga zgody użytkownika.
