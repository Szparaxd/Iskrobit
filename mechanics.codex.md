# Moduł mechaniczny do próby jednej kartki

**Rekomendowana hipoteza konstrukcyjna.** Wspólna podstawa i stały po jednej stronie czujnik, regulowany w trzech osiach. Jedną ruchomą kartkę łączy z podstawą próbny przegub płócienny. Ułożenie w drugim położeniu wyznacza osobna podpora po lewej. Podkładki pod prawym stosem wymuszają zmianę wysokości kartki. Próbka ma odwzorować ruch zamykania i otwierania tej samej kartki, w tym bezwładność, skręcenie i zmienny tor powrotu.

```text
Widok z góry — położenie prawe

  podpora lewa           grzbiet x=0                           krawędź wolna
  ────────────────────  ||═══════════════════════════════════════════╗
                        ||         kartka ok. 150 × 150 mm           ║══ języczek
                        ||═══════════════════════════════════════════╝   kaseta
                                                                     x →
```

W fazie mapowania kasetę można ustawić także obok górnej lub dolnej krawędzi bliżej grzbietu. Na końcu ruchu mały obrót na promieniu 150 mm daje głównie ruch pionowy. Przykładowo 5° daje `150 × sin(5°) ≈ 13,1 mm` w pionie, a promień poziomy zmienia się o `150 × (1 − cos(5°)) ≈ 0,57 mm` względem położenia płaskiego. Wprowadzenie języczka równolegle do płaskiej kartki w wąskie poziome szczęki wymaga innego toru, mechanicznego przekierowania lub umieszczenia czujnika w innej strefie. Do pierwszej próby preferowany jest czujnik uruchamiany składową pionową. [Plan pomiaru obwiedni](test-plan.codex.md).

## Parametry startowe do ustawienia na stole

| Parametr | Wartość lub zakres | Co zmierzyć |
|---|---|---|
| `pageWidth`, `pageLength` | 150 × 150 mm | Dwie redukowane próbki 100 × 120 mm są dopuszczalne do nauki cięcia. Próby decyzyjne wykonać na formacie 150 mm. |
| `pageThickness` | 1,5–2,0 mm po oklejeniu | Pięć punktów po wyschnięciu, każdą kartkę oznaczyć. |
| `hingeGap`, `hingeTapeWidth` | 3 i 4 mm, taśma płócienna 30–40 mm | Luz po wyschnięciu w obu kierunkach. Nie utwardzać klejem mostka płótna nad szczeliną. |
| `stackShim` | 0, 4, 8 mm pod prawą kartką | Użyć płaskich podkładek i zmierzyć rzeczywistą wysokość w punkcie czujnika. Zmiana podparcia może wymagać swobodniejszego przegubu. Osobno próba z analogicznym podniesieniem lewej podpory. |
| `tabLength`, `tabWidth` | 8 i 12 mm wysunięcia oraz 8–10 mm szerokości | Zaznaczenie trasy i obwiedni. Dodatkowo próbka 15 mm tylko gdy tor wymaga dłuższego języczka. Zaokrąglić wierzchołek. |
| `sensorBase` | Płyta lub listwa ok. 220 × 180 mm po stronie prawej z oddzielną podporą lewą | Sztywność i płaskość. Podział ułatwia ustawianie wysokości bez drukowania całej podstawy. |
| `adjustX`, `adjustY`, `adjustZ` | Regulacja kasety ±6 mm w dwóch osiach płaskich oraz 0–10 mm wysokości | Podłużne otwory, podkładki gr. 0,5/1/2 mm. Kasetę blokować przed serią, a pozycję zapisać. |
| `funnelClearance` | Wstępnie 0,5 i 1 mm na stronę względem zmierzonego języczka | Prześwit zależy od obwiedni ruchu. Sprawdzić swobodę ruchu przy odchyłkach. Otwór wymaga później osłony przed palcami. |
| `springGauge`, `springFreeLength` | CuSn6 0,15 i 0,20 mm grubości oraz 15–25 mm długości swobodnej | Stop, stan utwardzenia i siła powrotu. Dla tej samej geometrii wspornika sztywność rośnie z trzecią potęgą grubości. Zmiana z 0,15 na 0,20 mm daje około 2,37 razy większą sztywność. [Przykładowy materiał](https://smdmetals.com/blacha-braz-cusn6-cw452k/). |

## Budowa i kasety

1. Zmontować lewą podporę i płytę prawą. Zastosować płócienny przegub pomiędzy próbką a stałym kartonowym paskiem. Wzorcowy języczek wyciąć jako część karty. Wymienne warianty można mocować śrubą lub zaciskiem na stanowisku, z obszarem mocowania poza trasą pomiaru, a najbardziej obiecujący powtórzyć na integralnym języczku. Oznaczyć na podłożu wzorzec pozycji dla nagrania z boku.
2. Przewrócić kartkę w obie strony bez czujnika. Zarejestrować jej tor dla trzech grubości podkładek. Na tej podstawie ustawić kierunek kasety. Dodać oddzielny ogranicznik głębokości i stałą podporę kartki, aby siła ręki nie trafiała bezpośrednio w element pomiarowy.
3. **M4 i M3.** W M4 mocować krańcówkę na stałe, przyjmując tylko ruch w osi dźwigni. W M3 zastosować szeroką podatną dźwignię pośrednią, z ogranicznikiem siły/skoku po osiągnięciu przełączenia, według karty konkretnego przycisku. W obu sprawdzić, czy bez dopychania ręką osiągany jest stabilny odczyt na całej szerokości tolerancji.
4. **M1 i M2.** W M1 użyć jednej osadzonej, stępionej blaszki CuSn6 i stałego pola odizolowanego od podstawy. Dodać łagodną rampę po stronie powrotu języczka, niewielki sprężysty naddatek po zwarciu i ogranicznik maksymalnego ugięcia. Zacisk trzyma metal nawet przy pęknięciu w pobliżu mocowania. W M2 umieścić dwa współpłaszczyznowe pola na podatnej bazie, zwarcie uzyskać przez nacisk w dół na płaski mostek z jednej ciągłej folii, uwięziony w prototypowym uchwycie przed wysunięciem. Na obu kasetach doprowadzić przewody od nieruchomej strony i osłonić pola podczas obsługi.
5. **O2 i O5.** W O2 czarny kanał z przesłoną i jasnym punktem odniesienia do oceny przesłuchu. W O5 zacząć od osobnych par optycznych na dwóch regulowanych szczękach, jeśli pełna kartka nie mieści się w szczelinie katalogowej. TCST2103 ma szczelinę 3,1 mm, dlatego kartka 2 mm po wycentrowaniu zostawia nominalnie po 0,55 mm na stronę. Na stanowisku można użyć cieńszego integralnego języczka próbnego albo rozstawu 5–7 mm z parą dyskretną. Po rozszerzeniu szczeliny sprawdzić sygnał i przenikanie IR przez kartę. [Vishay TCST2103](https://www.vishay.com/docs/81147/tcst2103.pdf).

P1S służy do wydruku kasety i uchwytów tylko w razie potrzeby. Pierwszą kasetę można złożyć z płytki, kątownika i podkładek. PLA prototypowe, warstwa 0,2 mm i co najmniej trzy obrysy to założenia do wydruku przyrządu. Zmierzyć rzeczywisty wymiar części i dopasować otwory. Przy próbach z blachą osłonić ostrą strefę, a po każdym zacięciu odłączyć zasilanie i odnotować uszkodzenia. Stanowisko jest przeznaczone dla dorosłych.

## Co sprawdzić przed skalowaniem

Sztywna obudowa powinna przenosić siły od A/B i mocowania bloku bez ściskania grzbietu. Do pierwszej próby wielokartkowej wykorzystać trzy próbki z osobnymi pozycjami czujników, rzeczywistym grzbietem i ślepymi podkładkami w skrajnych strefach. Przy zbyt małym luzie w grzbiecie przenieść czujnik do stacjonarnej krawędzi. Szczelinę użytkową ocenić na docelowych grubościach i przy zniszczeniu. W późniejszej konstrukcji rozważyć uwięzioną śrubę pokrywy baterii i uwięzione przyciski panelu. Prototypowy klej i druk służą wyłącznie do prób konstrukcyjnych. [Ryzyka bezpieczeństwa](risks.codex.md).
