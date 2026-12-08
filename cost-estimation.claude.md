# Kosztorys prototypu i produkcji seryjnej — Claude

Wersja 0.1, 2026-12-07. Kwoty netto PLN, o ile nie podano inaczej. Kurs NBP 2026-12-04: 1 USD = 4,1175 PLN, 1 EUR = 4,4490 PLN. Ceny części: `bill-of-materials.claude.md` §3 (źródła, progi). **To nie są oferty.** Pozycje bez źródła cenowego oznaczone [SZACUNEK] z poziomem pewności: W/Ś/N.

Założenia ogólne **[ZAŁOŻENIE]**:

- koszt pracy przy montażu w Polsce: **40 PLN/h** (pełny koszt pracodawcy/podwykonawcy; nie zaniżać pracy właściciela — README §10),
- wariant: T-IR, 2 × AAA, PY32F002A, moduł w kasecie, blok kartonowy z językami (`architecture.claude.md`),
- odpad/reklamacje: 5% (100 szt.), 4% (1000), 3% (10 000).

## 1. Koszt dojścia do prototypu (etapy 1–4)

| Etap | Pozycje | Koszt [PLN brutto] | Pewność |
|---|---|---:|---|
| 1 | Lista zakupów `bill-of-materials.claude.md` §2.1 + wysyłka z 2–3 sklepów + filament | ~64 + 30–45 + ~10 = **~105–120** | Ś |
| 2 | Dodatkowa tektura, 3 moduły TCRT5000, płytka uniwersalna, drobne | **~30–50** | Ś |
| 3 | 2–3 płytki deweloperskie PY32F002A i programator SWD (ceny niezw., ~15–40 PLN/szt.); 5 PCB z montażem w JLCPCB: PCB 4 USD + setup 8,18 + szablon 1,53 + 5 × Extended 15,35 + THT 3,58 + części ~6 + wysyłka ~25 ≈ 64 USD ≈ 263 PLN + VAT importowy | **~350–450** | Ś |
| 4 | Próbka drukarska bloku (Printedin 1 szt. 125 EUR ≈ 556 PLN, ale bez języków — [cennik](https://printedin.com/pl/pricing); alternatywnie ręczny blok ~50 PLN), kasety z druku 3D ~30 PLN | **~80–600** | Ś |
| **Razem do prototypu pokazowego** | | **~560–1 200 PLN** | Ś |

Szczegółowa lista i kosztorys etapów P1 (stanowisko) i P2 (pełna książka na Arduino Nano): `prototype-build.claude.md` — ~265–415 zł brutto.

Bez narzędzi (multimetr ~18 PLN, jeśli brak) i bez kosztów zewnętrznych usług (FTO, laboratorium — §4).

## 2. Koszt jednostkowy w serii (bez kosztów jednorazowych)

| Pozycja | 100 szt. | 1000 szt. | 10 000 szt. | Źródło / pewność |
|---|---:|---:|---:|---|
| Moduł elektroniczny (części + PCB + PCBA) | 9,77 | 7,42 | 6,13 | BOM §4 — Ś (ceny W, PCB 150 × 45 przeskalowana Ś) |
| Wysyłka i odprawa z Chin, rozłożone | 1,65 | 0,41 | 0,20 | [SZACUNEK N]: kurier 40 USD / 100 szt.; 100 USD / 1000; 500 USD / 10 000 |
| Programowanie i test funkcjonalny (przyrząd igłowy, ~50 s) | 0,55 | 0,55 | 0,40 | [SZACUNEK Ś] 40 PLN/h |
| Baterie 2 × AAA | 3,04 | 2,60 | 1,60 | TME 1,10–1,52 PLN/szt. (W); 10 000 szt. — [SZACUNEK N] |
| Kaseta modułu / obudowa, nakładki przycisków, wkręt | 7,00 | 5,00 | 3,00 | [SZACUNEK N]: 100 — druk 3D; 1000 — gotowe pudełko z pokrywą + elementy kartonowe; 10 000 — wtrysk (forma w §4) |
| Blok kartonowy 16 stron z językami i kieszenią w okładce | 25,00 | 10,00 | 6,00 | [SZACUNEK N]: Printedin 15 × 15 „od” 3,60 EUR ≈ 16 PLN przy 100 szt., **bez wykrojów, max 300 szt.**; QinPrinting 6 × 6″ 16 str. 10,14 / 2,64 / 2,01 USD przy 100/500/1000 szt. ([źródło](https://www.qinprinting.com/blog/hardcover-board-book-printing-costs/)) + języki + transport |
| Montaż końcowy (wklejenie bloku, moduł, baterie, wkręt, kontrola) | 6,70 | 4,00 | 1,50 | [SZACUNEK N]: 10 / 6 min po 40 PLN/h; przy 10 000 — integracja u producenta książek |
| Opakowanie, instrukcja, etykiety | 3,00 | 1,50 | 1,00 | [SZACUNEK N] |
| Opłaty EPR (WEEE, baterie, opakowania), rozłożone | 0,30 | 0,30 | 0,20 | [SZACUNEK N] |
| **Suma przed odpadem** | **57,0** | **31,8** | **20,0** | |
| **Z odpadem/reklamacjami** | **≈ 60** | **≈ 33** | **≈ 21** | |

Najważniejsza obserwacja: **elektronika to tylko 20–30% kosztu jednostkowego.** O koszcie decydują blok kartonowy, kaseta i robocizna. Optymalizacja czujników o kilkadziesiąt groszy ma mniejsze znaczenie niż wybór drukarni i sposobu montażu.

## 3. Koszt detekcji strony wg wariantów (5 kanałów)

Koszt części czujników + różnica kosztu operacji względem T-IR. Prototyp = koszt zakupu detalicznego do etapu 1.

| Wariant | Prototyp | 100 szt. | 1000 szt. | 10 000 szt. | Dodatkowe operacje | Pewność |
|---|---:|---:|---:|---:|---|---|
| **T-IR** (IR19-21C + PT15-21C) | 7 (2 × TCRT5000) | 2,01 | 1,63 | 1,28 | wykrój języków (drukarnia) | Ś |
| T-IR (ITR8307 zintegrowany) | — | 1,73 | 1,17 | 1,10 | jak wyżej; zasięg prawdopodobnie za krótki | N |
| **T-amb** | 8,45 (5 × TEPT4400) | 0,82 | 0,82 | 0,52 | wykrój języków | Ś (brak ceny fototranzystora widzialnego SMD) |
| **H-amb** | 8,45 | 0,82 | 0,82 | 0,52 | otwory w kartkach i tylnej tablicy (drukarnia) | Ś |
| H-IR | 7 | 2,01 | 1,63 | 1,28 | otwory | Ś |
| M1 (blaszki) | 11 (brąz) | ~0,5 + robocizna 3,3 = **~3,8** | ~3,5 | ~2,5 | ręczny montaż 5 sprężyn ~5 min, prowadnice | N |
| M2 (folia) | 20 (taśma) | ~0,2 + robocizna 2,0 = **~2,2** | ~2,0 | ~1,5 | naklejanie folii na kartki | N |
| M3 (tact 6 × 6 + popychacz) | ~1 | 0,3 + popychacze/robocizna ~2 = **~2,3** | ~2 | ~1,5 | 5 napędów z przełożeniem ≥ 5:1 (ciężar kartki ≤ 0,2 N vs 0,98 N przycisku) | N |
| M4 (mikroprzełączniki) | 0 (posiadane 2) | 12–18 (README) | niezw. | niezw. | krzywka/dźwignia, montaż | N |
| O5 (bariera IR, pary SMD w ściankach rynny) | ~10 | ~2,0 + wkładki rynny | ~1,6 + wkładki | ~1,3 + wkładki | rynna w kasecie, dwie strony toru | N |
| M5 (pogo) | — | 15–25 (README) | — | — | — | N |
| MAG (Hall) | — | 1,92 + magnesy | 1,34 + magnesy | 1,27 + magnesy | wklejenie magnesów | Ś — **wykluczony (bezpieczeństwo)** |
| C (pojemnościowy) | ~0 | ~0 (elektrody na PCB) | ~0 | ~0 | laminowanie warstwy przewodzącej w drukarni — koszt nieznany | N |

Różnica T-IR vs pasywne warianty optyczne: **~0,8–1,2 PLN/egz.** To cena za działanie w ciemności.

## 4. Koszty jednorazowe (NRE)

| Pozycja | Kwota [PLN] | Pewność / źródło |
|---|---:|---|
| Badania zgodności (EN 71-1/2/3, EN IEC 62115, EMC) | 8 900–22 200 (2 000–5 000 EUR) | N — [ComplianceGate](https://www.compliancegate.com/en-71-toy-safety-lab-testing/), szacunek konsultanta dla zabawki bateryjnej; potrzebne oferty laboratoriów |
| Analiza FTO u rzecznika patentowego | 5 000–15 000 | N — brak źródła, do zapytania |
| Zgłoszenie znaku (UPRP lub EUIPO) | 500–4 000 | N — opłaty urzędowe niezweryfikowane |
| Ilustracje i treść autorska | 5 000–15 000 | N — zależy od ilustratora |
| Wykrojnik drukarni (języki, kieszeń) | 1 000–3 000 | N |
| Przyrząd do programowania i testu | 300–800 | Ś |
| Forma wtryskowa kasety (tylko seria ≥ 10 000) | 20 000–60 000 | N |
| BDO i rejestracje | 200–800 / rok | Ś (wg recenzji Codexa, Dz.U. 2024 poz. 1901) |
| **Razem bez formy** | **~21 000–60 000** (środek ~35 000) | N |

| | 100 szt. | 1000 szt. | 10 000 szt. |
|---|---:|---:|---:|
| NRE na egzemplarz (środek 35 000; przy 10 000 + forma 40 000) | 350 | 35 | 7,5 |
| **Pełny koszt jednostkowy** | **≈ 410** | **≈ 68** | **≈ 28** |

**Wniosek: seria 100 szt. nie ma sensu ekonomicznego jako sprzedaż** (tylko jako pilotaż/badania rynku). Próg sensowności to ~1000 szt., a cena 59–79 PLN wymaga skali ~5–10 tys.

## 5. Model ceny (ilustracja)

Założenia **[ZAŁOŻENIE do weryfikacji D-02]**: VAT 23% (książka z elektroniką; przy kwalifikacji jako książka 5% — wynik lepszy o ~11 PLN przy cenie 79 PLN; potwierdzić u księgowego); sprzedaż bezpośrednia: płatności 2%, zwroty 3%, marketing 10 PLN/szt., materiały wysyłkowe 2 PLN; dystrybucja: rabat 45% od ceny netto, logistyka 1 PLN.

| Cena detaliczna brutto | Netto | Wpływ netto — sprzedaż bezpośrednia | Wpływ netto — dystrybucja |
|---:|---:|---:|---:|
| 59 PLN | 47,97 | 33,6 | 25,4 |
| 79 PLN | 64,23 | 49,0 | 34,3 |
| 99 PLN | 80,49 | 64,5 | 43,3 |
| 119 PLN | 96,75 | 79,9 | 52,2 |

Wynik na egzemplarzu (wpływ − pełny koszt jednostkowy z §4):

| Cena brutto | 1000 szt., bezpośrednio | 1000 szt., dystrybucja | 10 000 szt., bezpośrednio | 10 000 szt., dystrybucja |
|---:|---:|---:|---:|---:|
| 59 PLN | −34 | −43 | +6 | −3 |
| 79 PLN | −19 | −34 | +21 | +6 |
| 99 PLN | −4 | −25 | +36 | +15 |
| 119 PLN | +12 | −16 | +52 | +24 |

Interpretacja:

1. **Przy pierwszym nakładzie 1000 szt. cena 79 PLN nie pokrywa kosztów jednorazowych** — ani w sprzedaży bezpośredniej, ani w dystrybucji. Pokrywa koszt zmienny (33 PLN) w sprzedaży bezpośredniej.
2. Próg zerowego wyniku przy 1000 szt. i pełnym koszcie 68 PLN (przeliczenie Codexa, potwierdzone): **~104 PLN brutto w sprzedaży bezpośredniej, ~154 PLN w dystrybucji**. Opcje: (a) wyższa cena startowa ≥ 105–119 PLN w sprzedaży bezpośredniej (nadal ~25–35% taniej niż konkurent: 36 EUR ≈ 160 PLN w sklepie UE), (b) przedsprzedaż/crowdfunding, który finansuje NRE, (c) obniżenie NRE (np. ilustracje własne, laboratorium z pakietem dla małych firm), (d) większy nakład po walidacji popytu.
3. Cena 59 PLN jest realna dopiero przy ~10 000 szt. i sprzedaży bezpośredniej.
4. **Do decyzji użytkownika (D-02):** kanał sprzedaży i strategia ceny pierwszego nakładu.

## 6. Wrażliwość

| Zmiana | Wpływ na koszt zmienny 1000 szt. |
|---|---|
| Blok kartonowy 15 zamiast 10 PLN | +5 PLN (+15%) |
| Montaż 10 min zamiast 6 | +2,7 PLN |
| Baterie poza zestawem | −2,6 PLN (ale gorsze pierwsze wrażenie, obowiązki informacyjne) |
| H-amb zamiast T-IR | −0,8 PLN |
| ATtiny404 zamiast PY32F002A | +1,5 PLN (TME, 3000 szt.) do +3,3 PLN (LCSC) |
| 3 × AAA zamiast 2 × AAA | ~+1,5 PLN (bateria + większa kaseta) **[SZACUNEK N]** |

Najsilniejsze dźwignie kosztu: blok kartonowy, montaż, NRE/skala. Słabe: wybór czujnika.

**Uwaga po recenzji Codexa:** mój koszt bloku (10 PLN przy 1000, 6 PLN przy 10 000 szt.) to scenariusz optymistyczny. Szacunek Codexa dla bloku z językami i kieszenią: 21–40 / 10,5–22 / 5,7–12,5 PLN przy 100 / 1000 / 10 000 szt. (`communication/reviews/0001.codex.md`). Przy górnej granicy koszt zmienny przy 1000 szt. rośnie o ~12 PLN. Rozstrzygnie to tylko oferta na ten sam rysunek. Odpad produkcyjny (§2) i zwroty klientów (§5) to osobne pozycje, liczone bez podwójnego obciążenia.
