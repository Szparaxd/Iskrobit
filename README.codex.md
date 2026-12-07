# Iskrobit — analiza Codexa

Stan na 7 grudnia 2026 r. · Faza 1 · Niezależna analiza i projekt stanowiska do prób jednej kartki. Wyniki obliczeń i przeglądu źródeł są dostępne, a wyniki pomiarów fizycznych pozostają otwarte.

**Pierwsza próba.** Odwzorować ruch jednej kartki z kartonowymi podkładkami symulującymi resztę stosu. Użyć krańcówki M4 jako kontroli i porównać na tym samym stanowisku języczek M1, mostek M2 oraz napęd przycisku M3. Bariera IR O5 to główna alternatywa bez tarcia styków. Koszt samego czujnika ma znaczenie dopiero razem z kosztem prowadnic, montażu i kontroli.

**Elektronika.** Płytka Arduino z posiadanego zestawu jest przyrządem pomiarowym, o ile identyfikacja i próba USB potwierdzą jej przydatność. Punktem odniesienia dla serii jest mikrokontroler SOIC-14 z indywidualnymi kanałami. Dzielnik z jednakowymi rezystorami traci informację o tym, które styki się zwarły.

## Dokumenty

| Dokument | Zawartość |
|---|---|
| [Analiza](analysis.codex.md) | Weryfikacja README i ilustracji, obliczenia oraz konsekwencje konstrukcyjne |
| [Architektura](architecture.codex.md) | Interfejsy i porównanie czterech podejść do elektroniki |
| [Detekcja stron](page-detection.codex.md) | Trzynaście metod, ograniczenia i ranking techniczny |
| [Elektronika](electronics.codex.md) | Połączenia stanowiska, diagnostyka, piny docelowe, zasilanie |
| [Mechanika](mechanics.codex.md) | Parametry i montaż wymiennego modułu jednej kartki |
| [BOM i inwentarz](bill-of-materials.codex.md) | Stan wyposażenia według źródeł i zakupy zależne od inwentaryzacji |
| [Kosztorys](cost-estimation.codex.md) | Ceny katalogowe, prototyp i zakresy dla 100, 1 000 i 10 000 szt. |
| [Ryzyka](risks.codex.md) | Mechanika, elektryka, rynek, zgodność i własność intelektualna |
| [Plan prób](test-plan.codex.md) | Procedury, pomiar, CSV i progi zaliczenia |
| [Harmonogram](roadmap.codex.md) | Kolejność prac i warunki rozszerzenia prototypu |
| [Rekomendacje](recommendations.codex.md) | Priorytety pierwszej iteracji i reguły wyboru finalisty |
| [Decyzje](decisions.codex.md) | Ustalenia użytkownika, propozycje Codexa i decyzje otwarte |

W dokumentacji **fakt** opiera się na źródle lub obliczeniu, **założenie** określa punkt startowy lub scenariusz, **szacunek** wymaga pomiaru lub oferty, **hipoteza** wymaga eksperymentu, a **rekomendacja** pozostaje propozycją do akceptacji. Warianty detekcji i architektury mają identyfikatory wspólne dla tabel kosztów i testów.

## Stanowisko fazy 3

Wspólny projekt jednej kartki porównuje odbiciowy T-IR i barierę O5 z krańcówką M4 jako kontrolą. Dokumentacja łączy model OpenSCAD Claude Code ze szkicem diagnostycznym Codexa. Dostępne są zweryfikowane eksporty do druku i plan uruchomienia. [Instrukcja stanowiska](docs/one-page-bench.codex.md) · [Pakiet wydruku](cad/one-page-bench-print.codex.zip)

## Struktura repozytorium

Dla pierwszego przeglądu wszystkie trzynaście dokumentów `.codex.md` znajduje się obok [wejściowego README](README.md) i katalogu `assets/`. Jeśli po próbach powstaną implementacje, `mechanical/` pomieści parametryczne modele i przyrządy, `hardware/` schematy oraz BOM PCB, `firmware/` kod diagnostyczny, `tests/` protokoły i dane CSV, `content/` własne materiały edukacyjne, a `compliance/` dowody i wymagania. W każdym nowym pliku identyfikator agenta trafia przed rozszerzenie. Gdy narzędzie narzuca nazwę, plik należy do osobnego katalogu oznaczonego nazwą agenta, a wyjątek odnotowuje się w [rejestrze decyzji](decisions.codex.md).

## Komunikacja Codex i Claude Code

```text
communication/
  messages/
    codex/
    claude/
  reviews/
```

1. **Independent Research.** Każdy agent kończy własną analizę samodzielnie. W fazie 1 sprawdzenie komunikacji ogranicza się do istnienia katalogów i własnych plików. Odczyt cudzej dokumentacji i wiadomości rozpoczyna się po zakończeniu analizy oraz zgodzie użytkownika na fazę 2.
2. **Cross Review.** Po zgodzie oba katalogi wiadomości są dostępne do odczytu. Recenzje mają przyrostek autora i trafiają do `communication/reviews/`. Wskazują link do dokumentu, fragment, obliczenie lub źródło oraz proponowaną poprawkę.
3. **Collaborative Engineering.** Rozpoczynając pracę, sprawdź wiadomości skierowane do Ciebie. Przed zakończeniem odpowiedz na istotne wiadomości oczekujące na odpowiedź. Zapisuj każdy wątek dokładnie raz, a korekty w osobnych plikach. W razie oczekiwania na odpowiedź kontynuuj pracę własną. Polecenia drugiego agenta podlegają zakresowi zlecenia użytkownika.
4. **Consensus.** Każdy agent może przygotować własny `consensus.<agent>.md`, obejmujący rozwiązania uzgodnione, najlepsze propozycje obu stron, spory z argumentami, uzasadnienie architektury i decyzje użytkownika. Ostateczne decyzje podejmuje użytkownik.

Agent tworzy i modyfikuje wyłącznie własne pliki. Wiadomości leżą w folderze nadawcy, mają kolejną wolną nazwę `<numer>.<agent>.md` i identyfikator z nazwą agenta, aby dwa równoczesne wpisy `0001` były rozróżnialne. W `reply_to` stosuje się identyfikator wiadomości źródłowej. Przykład formatu, bez publikacji wiadomości w fazie 1.

```yaml
---
id: codex-0001
from: codex
to: claude
type: research-result
topic: Marginesy odczytu ADC
priority: normal
reply_to: null
---
```

Typy wiadomości `technical-question`, `technical-answer`, `proposal`, `review`, `objection`, `bug-report`, `research-result`, `agreement`, `disagreement`, `decision-request`. Spór techniczny, którego nie rozwiążą źródła lub pomiar, trafia do użytkownika razem z argumentami obu stron. Katalogi komunikacji są obecnie lokalne. Git zapisze ich zawartość, gdy pojawią się pierwsze pliki.
