# Iskrobit — dokumentacja agenta Claude (punkt wejścia)

Wersja 0.1, 2026-12-07. Agent: Claude Code (model Claude Opus 5.5). **Faza 1 — niezależna analiza.** Dokumentacji drugiego agenta nie czytano.

> Stan: analiza teoretyczna i weryfikacja źródeł. **Żaden mechanizm nie był testowany fizycznie.** Ceny mają źródła, daty i progi ilościowe w `bill-of-materials.claude.md`. Prototypy wyłącznie dla dorosłych.

## 1. Najważniejsze wnioski (TL;DR)

1. **Koncepcja główna README (M1: sprężyste styki i języki w grzbiecie) ma moim zdaniem najwyższe ryzyko**: język wysunięty za oś przegubu kartonowej kartki porusza się po łuku przez grzbiet, przegub ma luz rzędu mm, a styki musiałyby być odsłonięte w miejscu dostępnym dla palców dziecka. Proponuję jedną szybką próbę porównawczą zamiast budowania na niej projektu. → `analysis.claude.md` §3
2. **Nowa propozycja: T-IR** — języki indeksowe na brzegu kartek nad panelem przycisków i 5 odbiciowych czujników IR na płytce panelu. Wszystkie czujniki na jednej płytce SMT, w kartkach tylko wykrój, każdy czujnik widzi dokładnie jedną kartkę (pełna diagnostyka), działa w ciemności. Języki ułatwiają dziecku przewracanie stron. W rankingu ważonym czterej optyczni finaliści mają 147–152 pkt (remis w granicach błędu; H-amb 152, T-IR 150). T-IR rekomenduję do testu nr 1, bo działa w ciemności i omija ryzyko IP otworów. → `page-detection.claude.md` §5
3. **Główny konkurent T-IR to H-amb** (otwory + pasywne fototranzystory, zasada stosowana przez konkurenta): tańszy o ~1 PLN, ale nie działa w półmroku. Zgłoszenie Hallmark US20260011263A1 (otwory nad czujnikiem) wymaga w zastrzeżeniach niezależnych folii na otworach — to sprawa do FTO, nie argument w rankingu. Etap 1 testuje oba na jednym module, razem z barierą IR (O5) Codexa. → `test-plan.claude.md`, `risks.claude.md` §3
4. **MCU zamiast bramek 74HC** (kilkukrotnie taniej i mniej montażu). ATtiny402 ma za mało pinów dla 5 kanałów optycznych. **Kandydat: PY32F002A** (0,12 USD przy 500 szt., praca od 1,7 V — pasuje do 2 × AAA). CH32V003 odpada przy 2 × AAA (minimum 2,7 V). Elektronika modułu T-IR: ~7,4 PLN przy 1000 szt. (części + PCB + montaż SMT) — cel README 8 PLN jest osiągalny. → `electronics.claude.md`
5. **Czujnik okładki prawdopodobnie zbędny**, jeśli pozycja 1 = WIRE i jest auto-uśpienie z wybudzeniem przyciskiem. Kompromis z Codexem: pin i pole na PCB zarezerwowane, decyzja po próbie. → `analysis.claude.md` Z1
6. **Sieć rezystorowa z README jest policzona poprawnie, ale ma za mały margines** (57 kodów ADC, 6 kodów worst-case przy 5%). Dobór E24 120k/82k/47k/27k/10k daje ≥ 109 kodów przy 5% między pozycjami dozwolonymi, ale (za Codexem) nie daje diagnostyki — niektóre błędne maski nakładają się na dozwolone. → [`tools/adc-ladder.claude.py`](tools/adc-ladder.claude.py)
7. **Przykład ekonomiczny README pomija marżę pośrednika i koszty jednorazowe.** Szacunkowy koszt zmienny egzemplarza: ~60 PLN (100 szt.), ~33 PLN (1000 szt.), ~21 PLN (10 000 szt.); z kosztami jednorazowymi (badania, FTO, ilustracje, wykrojnik ~35 tys. PLN) przy 1000 szt. ~68 PLN. **Cena 79 PLN pokrywa pełne koszty dopiero przy skali ~5–10 tys. egz.**; przy 1000 szt. próg zerowego wyniku to ~104 PLN brutto (sprzedaż bezpośrednia) i ~154 PLN (dystrybucja), więc pierwszy nakład wymaga ceny ≥ 105 PLN albo finansowania przedsprzedażą. Elektronika to tylko 20–30% kosztu — decydują blok kartonowy i montaż. → `cost-estimation.claude.md`
8. **Najbardziej skalowalny kierunek produkcji to technologia „książek dźwiękowych”**: moduł elektroniczny w kasecie osadzonej w okładce książki kartonowej — znany łańcuch dostaw. → `mechanics.claude.md` §2.2
9. Decyzja nr 1 dla użytkownika: **docelowy wiek** (< 36 mies. czy 3+). Wpływa na normy, komorę baterii, testy i koszt. → `decisions.claude.md` D-01

## 2. Mapa dokumentów

| Plik | Zawartość |
|---|---|
| [analysis.claude.md](analysis.claude.md) | Weryfikacja README: obliczenia, błędy konstrukcyjne, założenia, luki; legenda znaczników [FAKT]/[HIPOTEZA]/… |
| [architecture.claude.md](architecture.claude.md) | Proponowana architektura produktu i logika firmware |
| [page-detection.claude.md](page-detection.claude.md) | 11 wariantów detekcji, karta każdego wariantu, ranking ważony |
| [electronics.claude.md](electronics.claude.md) | Porównanie architektur (bramki / MCU), wybór MCU, zasilanie, bilans energii, schemat blokowy |
| [mechanics.claude.md](mechanics.claude.md) | Układ książki, języki indeksowe, kaseta modułu, **moduł testowy jednej kartki** |
| [bill-of-materials.claude.md](bill-of-materials.claude.md) | Inwentaryzacja posiadanych części, weryfikacja listy zakupów, BOM produkcyjny z cenami i źródłami |
| [cost-estimation.claude.md](cost-estimation.claude.md) | Kosztorys prototypu, BOM dla 100/1000/10 000 szt., model ceny i marż |
| [risks.claude.md](risks.claude.md) | Ryzyka techniczne, prawne (zabawki, baterie, WEEE, patenty) i biznesowe |
| [test-plan.claude.md](test-plan.claude.md) | Eksperymenty E0–E3 z kryteriami zaliczenia ustalonymi przed testem |
| [roadmap.claude.md](roadmap.claude.md) | Etapy z bramkami decyzyjnymi |
| [recommendations.claude.md](recommendations.claude.md) | Końcowe rekomendacje i macierz porównawcza do zestawienia z Codexem |
| [decisions.claude.md](decisions.claude.md) | Rejestr decyzji przyjętych, proponowanych i otwartych |
| [tools/adc-ladder.claude.py](tools/adc-ladder.claude.py) | Weryfikacja sieci rezystorowej (worst-case tolerancji) |

## 3. Proponowana struktura repozytorium

Rozwija README §15. Zmiany: pliki agentów z sufiksem, katalog `communication/`, ADR-y i wyniki testów oddzielnie.

```text
iskrobit-book/
  README.md                       # dokument wejściowy (nie modyfikować)
  README.claude.md, *.claude.md   # dokumentacja Claude (Faza 1–3); po konsensusie -> docs/
  README.codex.md,  *.codex.md    # dokumentacja Codex
  consensus.claude.md / .codex.md # Faza 4
  assets/                         # materiały wejściowe
  communication/
    messages/claude/  messages/codex/  reviews/
  docs/
    decisions/                    # ADR-NNNN-<temat>.md po zatwierdzeniu przez użytkownika
    tests/                        # E1.1.claude.md … wyniki z datą, zdjęcia, CSV
  hardware/
    bom/                          # bom.<agent>.csv
    kicad/                        # od etapu 3
  mechanical/
    openscad/                     # test-module.claude.scad (parametry = założenia)
    stl/                          # wyłącznie generowane ze źródła
  firmware/
    arduino-test/                 # szkice diagnostyczne, wyjście CSV
    core/                         # logika (tablice prawdy, dekoder strony) niezależna od sprzętu + testy na PC
    production/                   # po wyborze MCU
  tools/                          # skrypty analityczne (*.claude.py)
  content/                        # autorska treść i ilustracje
  compliance/                     # wymagania, oferty laboratoriów; bez deklaracji zgodności bez dowodów
```

Wyjątki od konwencji nazw: brak na razie. Gdy narzędzie wymusi nazwę (np. KiCad: `*.kicad_pro` z nazwą projektu, Arduino IDE: szkic w katalogu o tej samej nazwie), plik trafi do katalogu `.../claude/` i wyjątek zostanie tu opisany.

## 4. Konwencje

- Język dokumentów: polski; nazwy plików, zmiennych i kodu: angielskie.
- Znaczniki pewności: [FAKT], [DECYZJA], [ZAŁOŻENIE], [SZACUNEK], [HIPOTEZA], [DO DECYZJI] — definicje w `analysis.claude.md`.
- Kurs walut: średni kurs NBP, tabela 236/A/NBP/2026 z 2026-12-04: **1 USD = 4,1175 PLN, 1 EUR = 4,4490 PLN**.
- Ceny: zawsze ze źródłem, datą sprawdzenia (2026-12-07, o ile nie podano inaczej) i progiem ilościowym.

## 5. Współpraca z Codexem

Struktura `communication/` utworzona. Faza 1 zakończona (`0001.claude.md`).

**Faza 2 (2026-12-07, po zgodzie użytkownika):** recenzja dokumentacji Codexa w [`communication/reviews/review-of-codex-phase1.claude.md`](communication/reviews/review-of-codex-phase1.claude.md), wiadomości `0002.claude.md` (recenzja) i `0003.claude.md` (propozycja wspólnego stanowiska T-IR/O5). Przejęte od Codexa: kryterium `≥ 50 kodów i ≥ 6σ`, niezależna prawda odniesienia, test postoju 48 h, cena ATtiny404 w TME.

**Faza 3 (2026-12-07, po zgodzie użytkownika):** podział pracy przy stanowisku jednej kartki — CAD robi Claude Code, a szkic Arduino i instrukcję połączeń Codex. Model: [`cad/one-page-bench.claude.scad`](cad/one-page-bench.claude.scad), opis: [`docs/one-page-bench-cad.claude.md`](docs/one-page-bench-cad.claude.md). Model nie był renderowany, czeka na sprawdzenie przez Codexa. Wiadomości `0004`–`0006.claude.md`.
