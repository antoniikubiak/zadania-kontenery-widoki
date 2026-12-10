# Kontenery i widoki w C++ — zadania laboratoryjne

**Standard:** C++20  
**CMake:** ≥ 3.12

| Folder | Poziom | Temat |
|---|---|---|
| `zadanie_1` | Podstawowe+ | Magazyn: `vector`, `map`, `std::erase_if`, remisy |
| `zadanie_2` | Praktyczne | Bezpieczne zakresy `span` i `string_view` |
| `zadanie_3` | Praktyczne+ | Parsowanie i agregacja pomiarów bez kopiowania pól |
| `zadanie_4` | Praktyczne+ | Drużyna w Śródziemiu: złożone potoki ranges |
| `zadanie_5` | Rozszerzenie | Droidy Rebelii: leniwość i koszt obliczeń |

Każdy folder zawiera `CMakeLists.txt` i `main.cpp`. Uzupełnij funkcje oznaczone `TODO`; testów w sekcji `Testy - NIE MODYFIKUJ` nie zmieniaj. Programy są samodzielne i nie wymagają dodatkowych bibliotek.

```powershell
cd zadanie_1
cmake -S . -B build
cmake --build build
.\build\Debug\zadanie_1.exe
```

W generatorach CMake, które nie tworzą konfiguracji `Debug`, plik wykonywalny może być bezpośrednio w `build`. Zadanie jest zaliczone, gdy program wypisze `Wynik: N/N`.

## Zadanie 1 — Magazyn zaopatrzenia

Po ekspedycji trzeba podsumować towary w magazynie i usunąć zbyt niskie stany. Nazwy produktów w wektorze mogą się powtarzać.

- **(a)** `zlicz_produkty`: zwróć `std::map<std::string, int>` z liczbą wystąpień każdej nazwy. Użyj `operator[]` do aktualizacji licznika. Mapa ma zachować porządek leksykograficzny.
- **(b)** `usun_krotkie`: usuń z wektora nazwy krótsze niż `min_dlugosc` przez `std::erase_if`. Zachowaj kolejność pozostałych elementów.
- **(c)** `najpopularniejszy`: zwróć nazwę o największej liczbie wystąpień. Przy remisie wybierz leksykograficznie pierwszą nazwę; dla pustej mapy zwróć pusty napis.
- **(d)** `usun_niskie_stany`: z mapy stanów magazynowych usuń wpisy z liczbą sztuk mniejszą niż `minimum`, również przez `std::erase_if`.
- Wyjaśnij krótko, dlaczego `std::map` rozstrzyga remis według nazw i co zmieniłoby użycie `std::unordered_map`.

**Oczekiwane wyjście:**

```text
[OK]   zliczanie powtorzen
[OK]   klucze mapy sa uporzadkowane
[OK]   usuwanie krotkich nazw bez zmiany kolejnosci
[OK]   najpopularniejszy produkt i remis leksykograficzny
[OK]   brak popularnego produktu dla pustej mapy
[OK]   usuwanie niskich stanow przez erase_if
[OK]   puste dane i progi graniczne
Wynik: 7/7
```

## Zadanie 2 — Widoki na zakresy i napisy

Napisz wspólne operacje dla danych z `vector`, `array` i tablicy C, a także funkcje odczytujące fragmenty napisów bez alokacji.

- **(a)** `suma`: oblicz sumę elementów `std::span<const int>` jako `long long`. Funkcja ma przyjmować dane z `vector`, `array` i tablicy C.
- **(b)** `suma_fragmentu`: zwróć sumę fragmentu opisanego przez `poczatek` i `dlugosc`. Wykorzystaj `subspan`; jeśli fragment wykracza poza zakres, zwróć `0` i nie wywołuj `subspan` z niepoprawnymi argumentami.
- **(c)** `wyzeruj_ujemne`: przez `std::span<int>` zamień wartości ujemne na zero; modyfikuj oryginalne dane.
- **(d)** `ma_prefiks` i `ma_sufiks`: użyj odpowiednio `starts_with` i `ends_with`. Pusty prefiks/sufiks pasuje do każdego napisu.
- **(e)** `fragment_po_separatorze`: zwróć widok na część po **pierwszym** separatorze; przy braku separatora zwróć pusty widok. Zachowaj dodatkowe separatory w wyniku.
- Dołącz krótkie wyjaśnienie: dlaczego widok zwrócony z lokalnego `std::string` byłby wiszący oraz co może unieważnić `span` utworzony z `vector`.

**Oczekiwane wyjście:**

```text
[OK]   suma dla vector, array i tablicy C
[OK]   subspan i bezpieczna obsluga zakresu poza danymi
[OK]   modyfikacja przez span
[OK]   sprawdzanie prefiksu, rowniez pustego
[OK]   sprawdzanie sufiksu
[OK]   pierwszy separator i pusty fragment koncowy
[OK]   brak separatora
Wynik: 7/7
```

## Zadanie 3 — Dziennik temperatur

Wiersze dziennika mają format `miasto;temperatura`, np. `Gdansk;-3`. Najpierw sparsuj wiersze jako widoki, następnie zbuduj raport per miasto.

- **(a)** `podziel`: rozbij `std::string_view` na pola bez kopiowania. Zachowaj puste pola, także końcowe; pusty wiersz jest jednym pustym polem.
- **(b)** `parsuj_pomiar`: zaakceptuj dokładnie dwa pola, niepustą nazwę miasta i całe pole temperatury poprawnie sparsowane przez `std::from_chars`. Odrzuć spacje, puste liczby, nadmiarowe znaki i przepełnienie. Stosuj składnię `from_chars`: znak `-` jest dozwolony, ale początkowy `+` nie.
- Przy błędzie zwróć `false` i pozostaw obiekt wynikowy bez zmian. `miasto` w udanym wyniku jest `string_view` i nie przejmuje własności znaków.
- **(c)** `agreguj_pomiary`: przetwórz wektor wierszy, pomiń niepoprawne rekordy i zwróć `std::map<std::string, Statystyka>`. Dla każdego miasta policz liczbę rekordów, sumę temperatur, minimum i maksimum.
- Pierwszy poprawny pomiar miasta inicjalizuje jego minimum i maksimum. Załóż, że suma pomiarów mieści się w `long long`.
- W raporcie klucze muszą posiadać tekst niezależnie od wejściowego wektora. Nie wolno przechowywać w nim `string_view` wskazujących na argumenty funkcji.

**Oczekiwane wyjście:**

```text
[OK]   podzial wiersza na pola
[OK]   zachowanie pustego pola na koncu
[OK]   pusty wiersz to jedno puste pole
[OK]   poprawny pomiar ujemny
[OK]   odrzucenie niepelnej i pustej nazwy
[OK]   odrzucenie nadmiarowych pol, spacji i blednych liczb
[OK]   blad parsowania nie zmienia wyniku
[OK]   agregacja liczby, sumy i ekstremow miasta
[OK]   niezalezne statystyki wielu miast
[OK]   raport nie przechowuje wiszacych string_view
[OK]   pominiecie wszystkich niepoprawnych wierszy
Wynik: 11/11
```

## Zadanie 4 — Drużyna przed wyprawą do Mordoru

Przed wyruszeniem do Mordoru drużyna ocenia gotowość swoich członków w punktach. Przygotuj ranking, listę wędrowców spełniających próg i widoki na przeciwną kolejność rankingu.

- **(a)** `sortuj_po_punktach`: posortuj wektor malejąco przez `std::ranges::sort` z projekcją `&Wedrowiec::punkty`. Ocena równa progowi spełnia warunek gotowości.
- **(b)** `najlepsi`: z już posortowanej drużyny zwróć maksymalnie `limit` imion z wynikiem co najmniej równym progowi. Zbuduj leniwy potok `filter | transform | take`.
- **(c)** `ponizej_progu`: zwróć imiona wędrowców poniżej progu, zachowując ich kolejność z zakresu wejściowego.
- **(d)** `odwrocony_ranking`: zwróć imiona w odwrotnej kolejności bez sortowania ani kopiowania całych struktur. Użyj `views::reverse` i `views::transform`.
- **(e)** `policz_ponizej_progu`: użyj `std::ranges::count_if`; granica jest ścisła (`punkty < prog`), więc wynik równy progowi oznacza spełnienie progu.
- Potoki materializuj do `std::vector<std::string>` pętlą. Nie modyfikuj wejściowej drużyny w funkcjach zwracających listy.

**Oczekiwane wyjście:**

```text
[OK]   ranking druzyny wedlug punktow gotowosci
[OK]   pierwsi gotowi wedrowcy z potoku i limitem
[OK]   wynik rowny progowi jest zaliczany
[OK]   limit zero i pusty wynik
[OK]   drugi potok zachowuje kolejnosc druzyny
[OK]   widok reverse bez sortowania kopii
[OK]   count_if i granica progu gotowosci
[OK]   puste zakresy dla potokow
Wynik: 8/8
```

## Zadanie 5 — Kalibracja droidów astromechanicznych

Na pokładzie statku Rebelii trwa kalibracja droidów astromechanicznych. Numery seryjne są kolejnymi dodatnimi liczbami; do kalibracji nadają się numery parzyste, które nie dzielą się przez 3. Wynik to kwadrat numeru seryjnego.

- **(a)** `sygnatury_droidow`: zbuduj potok od `std::views::iota(1LL)`, użyj `filter` dla obu warunków, `transform` do obliczenia kwadratu oraz `take(ile)` do ograniczenia wyników.
- Zwróć dane w `std::vector<long long>`, materializując widok pętlą (C++20).
- Przed mnożeniem pracuj na `long long`; załóż, że kwadraty żądanych numerów seryjnych mieszczą się w tym typie.
- Dodatkowy parametr wyjściowy `wykonane_kalibracje` ma liczyć wywołania funkcji transformującej. Ustaw go na zero na początku wywołania.
- Wykorzystaj licznik do wykazania leniwości: dla `ile == 0` transformacja nie może być wywołana, a dla `ile > 0` ma być wywołana tylko dla wyników rzeczywiście pobranych. Sam filtr może sprawdzić więcej numerów seryjnych.

**Oczekiwane wyjście:**

```text
[OK]   filtrowanie numerow i obliczanie sygnatur
[OK]   leniwosc: transformacja tylko dla pobranych droidow
[OK]   take ogranicza liczbe obliczen
[OK]   pusty wynik nie uruchamia transformacji
Wynik: 4/4
```
