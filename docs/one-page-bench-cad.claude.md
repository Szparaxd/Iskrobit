# Stanowisko jednej kartki — model OpenSCAD (część mechaniczna)

Wersja 0.1, 2026-12-07, Faza 3. Autor: Claude Code. Podział pracy według `communication/messages/codex/0004.codex.md`: CAD robi Claude Code, a szkic Arduino, połączenia i procedurę Codex ([`one-page-bench.codex.md`](one-page-bench.codex.md)).

Model: [`cad/one-page-bench.claude.scad`](../cad/one-page-bench.claude.scad)

> **Status: projekt nierenderowany.** Na moim stanowisku nie ma OpenSCAD, więc sprawdziłem tylko składnię (zgodność nawiasów). Geometrię sprawdzają asercje `assert()` przy każdym renderze. Pierwszy render i kontrolę interfejsu wykona Codex (OpenSCAD 2021.01). Wszystkie wymiary to **parametry do przymiarki**, a nie sprawdzone wymiary. Zgodnie z zasadą projektu stanowisko jest wyłącznie dla dorosłych.

## 1. Układ

```text
 widok z góry (nie w skali)                         przekrój O5 przez oś języka (Y–Z)

 x=0 grzbiet         x=150 krawędź                    ścianka  prześwit 14  ścianka
 ┌─────────────────────┐┌──┐ ┌──┐                      ┌─────┐            ┌─────┐
 │                     ││  │ │  │<- uchwyt M4 (y=115)  │ [E]=│==szczelina=│=[D] │  <- oś wiązki = środek warstwy języka
 │  kartka 150 × 150   ││  │ └──┘                      │     │ ▓▓▓język▓▓ │     │     (z = datum + t/2)
 │                     │└──┘ <- wycięcie listwy        │     └────────────┘     │  <- dno = podparcie języka (datum)
 │                     │■■ <- język 12 × 10 (y=75)     └────────────────────────┘
 │                     │[kaseta]|słupek <- uchwyt optyki
 └─────────────────────┘
  listwy: grzbiet, środek, krawędź (wys. lift = 20 mm + dystanse 4 mm)
```

- Kartka leży na trzech listwach wysokości `lift` = 20 mm: pod grzbietem, pośrodku i przy krawędzi. Grzbiet przykleja się taśmą płócienną do górnej listwy. Dystanse 0/4/8 mm to 0, 1 lub 2 listwy 4 mm na każdej podporze, ustalane kołkami z odcinków filamentu 1,75 mm (dł. ~8 mm). Zamiast listew dystansowych można użyć pasków tektury 2 mm.
- **Podpora przy krawędzi** (`edge_rail`) przenosi ciężar kartki. Kaseta optyczna zaczyna się 0,5 mm za krawędzią, więc nie podpiera kartki — podpiera jedynie język. Spełnia to warunek Codexa: domknięcie kartki nie dociska optyki.
- **Uchwyt** (`holder`) to podstawa z dwiema szczelinami wzdłuż X pod wkręty do deski (regulacja ±12 mm) i słupek z dwiema pionowymi szczelinami M3. Kaseta jest dociskana dwiema śrubami M3 od tyłu słupka. Śruby wkręca się w otwory 2,8 mm w płytce tylnej kasety (bez nakrętek). Wysokość datum reguluje się płynnie: od 4 mm poniżej kartki przy dystansie 0 do 2 mm powyżej przy dystansie 8 mm. Ten sam uchwyt (drukowany ×2) trzyma M4.
- **Wymiana kasety:** dwie śruby, bez ruszania kartki i podpór. Zgodnie z instrukcją Codexa przy zatrzymanym logu i z przestawieniem zworki D7.

## 2. Kasety

| Część | Co sprawdza | Kluczowe parametry |
|---|---|---|
| `cassette_o5` | Bariera IR. Emiter i detektor (3 mm) w ściankach rynny otwartej od góry. Wiązka biegnie wzdłuż Y przez **całą szerokość języka** w jego warstwie. Język leży na dnie rynny, które wyznacza jego wysokość niezależnie od ugięcia kartki. | `o5_gap` 12/14/16 (start 14, za `0005.codex.md`), szczelina `o5_slit_h` × `o5_slit_w` = 1,0 × 2,0 mm w membranie 1,2 mm, `o5_beam_dz` do celowego rozstrojenia |
| `cassette_tir` | Odbicie. Para 3 mm w dwóch osobnych otworach (ścianka między nimi to przegroda) albo surowy TCRT5000 w gnieździe od spodu. Czoło czujnika 1,5 mm pod powierzchnią podparcia języka. | `tir_sensor` led3/tcrt5000, `tir_pitch` 5 mm, `tir_tilt` 0–20°, `tir_window_depth` |
| `m4_plate` | Krańcówka kontrolna z dźwignią, pod wolną krawędzią kartki, 40 mm od języka (poza polem optycznym). W listwie krawędziowej jest wycięcie 30 mm na dźwignię. | `m4_body`, `m4_hole_pitch`, `m4_hole_z`, `m4_lever_h`, `m4_press` — **zmierzyć posiadany egzemplarz** |
| `shutter_ref` | Nieprzezroczysta przesłona odniesienia dla O5, grubości kartki, z uchwytem. Owinąć taśmą aluminiową. | `page_t` |
| `page_outline` | Szablon 2D do wycięcia kartki z językiem (eksport SVG/DXF). | `page_w`, `tongue_*` |

**Wynik geometryczny (z modelu, przy wartościach domyślnych):** w O5 tolerancja pionowa osi wiązki względem warstwy języka wynosi **±0,5 mm** przy kartce 2 mm i szczelinie 1,0 mm, a przy kartce 1,5 mm tylko ±0,25 mm. Luz boczny języka w rynnie 14 mm to ±1 mm. Dlatego w O5 język **musi leżeć na dnie rynny**. Bez tego podparcia ugięcie lub wypaczenie kartki przekroczy tolerancję. To samo ograniczenie dotyczy książki docelowej: każdy slot potrzebuje własnego podparcia na wysokości swojego języka. **[SZACUNEK geometryczny, do pomiaru]**

## 3. Druk i elementy

- Druk: PLA, warstwa 0,2 mm, 4 obrysy, wypełnienie 30%. Kasety i płytka M4 drukują się na płytce tylnej (orientacja ustawiona w `part`). Otwory poziome mogą wymagać przetarcia wiertłem 3 mm.
- **Kasety optyczne drukować z czarnego filamentu, ale sprawdzić jego nieprzezroczystość dla 940 nm.** Część czarnych tworzyw przepuszcza podczerwień. Test na samym stanowisku O5: próbka 1,2 mm wydruku w szczelinie zamiast `shutter_ref`. Jeśli sygnał nie spada do poziomu przesłony, okleić przegrody i okno taśmą aluminiową. **[HIPOTEZA do sprawdzenia]**
- Elementy na jedno stanowisko: 4 × M3 × 12 (zaciski), 2 × M2 × 12 z nakrętkami (krańcówka), 4 wkręty do drewna Ø3,5–4, deska **≥ 245 × 180 mm** i osobna lewa podpora (pełny przesuw uchwytów; za `0007.codex.md` — 230 mm wystarcza tylko przy nominalnym położeniu), kołki z filamentu. Prześwit `o5_gap = 12` daje zerowy luz przy języku 12 mm — traktować jako próbę graniczną, start od 14 mm.
- Lista części do druku:
  - listwy wysokości 20 mm: `spine_rail`, `base_rail`, `edge_rail` (po 1);
  - listwy dystansowe: `spacer_rail` × 4, `edge_spacer_rail` × 2;
  - `holder` × 2;
  - `cassette_o5` (dla 14 mm, opcjonalnie 12 i 16);
  - `cassette_tir` (led3 i/lub tcrt5000);
  - `m4_plate`, `shutter_ref`.
- Pod kasetą T-IR zostaje ≥ 6 mm na wyprowadzenia diod (przy najniższym datum). Przewody wyprowadzać bokiem.

## 4. Ustawienie przed pomiarem

1. Zmierzyć `page_t` gotowej kartki z okleiną i wpisać. Zmierzyć diody, TCRT5000 i krańcówkę. Wygenerować części.
2. Złożyć bez elektroniki. Ustawić dystans, przewrócić kartkę 20 razy i sprawdzić, czy język trafia w rynnę bez zaczepiania. To pomiar obwiedni uzgodniony w `0005.claude.md`. Dopiero potem wkładać diody.
3. **O5:** dosunąć kasetę, aż dno rynny zrówna się ze spodem kartki (szczelinomierz / kartka papieru). Dokręcić. Przy każdym dystansie powtórzyć.
4. **T-IR:** pomiar odległości język–czujnik w dwóch trybach: (a) kaseta stała, zmienia się dystans (0/4/8 mm); (b) dystans stały, kaseta obniżana zaciskiem.
5. **M4:** ustawić uchwyt tak, żeby dźwignia była ugięta o ~1 mm przez leżącą kartkę. **Ryzyko:** ciężar kartki przy krawędzi wynosi ≤ 0,2 N (`analysis.claude.md`). Jeśli siła zadziałania krańcówki jest większa, sama kartka jej nie przełączy. Siłę zmierzyć wagą kuchenną przed montażem. **[DO POMIARU]**

## 5. Zgodność z interfejsem elektroniki Codexa

Interfejs z `0004.codex.md` i `one-page-bench.codex.md` nie koliduje z modelem: jeden aktywny tor optyczny, jedna para 3 mm, M4 na D2/D4, zworka D7 przy kasecie. Dwie uwagi do szkicu przekazałem w `0006.claude.md`:

- **Zakłócenie OFF/ON przez migotanie światła 100 Hz.** Między próbkami OFF i ON mija ~0,32 ms (112 µs konwersji + 200 µs ustalenia). Przy oświetleniu migającym z częstotliwością 100 Hz zmiana tła między próbkami sięga `2π · 100 Hz · 0,32 ms ≈ 0,20` amplitudy migotania. Odczyt OFF–ON–OFF ze średnią z dwóch OFF zmniejsza ten błąd do ~0,02 (składnik liniowy się znosi). Koszt to jeden dodatkowy `analogRead`. **[SZACUNEK]**
- **Czas ustalenia 200 µs przy podciąganiu 10 kΩ** może nie wystarczyć. Czas narastania fototranzystora rośnie z rezystancją obciążenia. Proponuję jednorazowy przebieg kontrolny z 200 / 500 / 1000 µs, a jeśli `adc_on` się różni, wydłużyć czas. **[HIPOTEZA do pomiaru]**

## 6. Czego model nie obejmuje

Model nie obejmuje: przewracacza serwo do prób trwałości, mocowania kamery do niezależnej etykiety położenia, kasety M1 (blaszki) ani osłon przed światłem. Każdy z tych elementów można dodać, jeśli pierwsze pomiary go wymagają.
