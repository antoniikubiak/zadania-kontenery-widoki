#include <array>
#include <cstddef>
#include <iostream>
#include <span>
#include <string>
#include <string_view>
#include <vector>

long long suma(std::span<const int> dane) {
    // TODO: oblicz sumę elementów.
    (void)dane;
    return 0;
}

long long suma_fragmentu(std::span<const int> dane, std::size_t poczatek, std::size_t dlugosc) {
    // TODO: użyj subspan; zwróć 0, gdy żądany fragment wykracza poza dane.
    (void)dane;
    (void)poczatek;
    (void)dlugosc;
    return 0;
}

void wyzeruj_ujemne(std::span<int> dane) {
    // TODO: zamień wartości ujemne na zero.
    (void)dane;
}

bool ma_prefiks(std::string_view tekst, std::string_view prefiks) {
    // TODO: sprawdź prefiks bez kopiowania tekstu.
    (void)tekst;
    (void)prefiks;
    return false;
}

bool ma_sufiks(std::string_view tekst, std::string_view sufiks) {
    // TODO: sprawdź sufiks, nie zakładając, że widok kończy się znakiem '\0'.
    (void)tekst;
    (void)sufiks;
    return false;
}

std::string_view fragment_po_separatorze(std::string_view tekst, char separator) {
    // TODO: zwróć widok na część po pierwszym separatorze.
    (void)tekst;
    (void)separator;
    return {};
}

// ---------------------------------------------------------------------------
// Testy - NIE MODYFIKUJ
// ---------------------------------------------------------------------------
namespace {
int zaliczone = 0;
int wszystkie = 0;

void sprawdz(bool warunek, const std::string& opis) {
    ++wszystkie;
    if (warunek) ++zaliczone;
    std::cout << (warunek ? "[OK]   " : "[BLAD] ") << opis << '\n';
}
}

int main() {
    const std::vector<int> v{1, 2, 3, 4};
    const std::array<int, 3> a{10, 20, 30};
    const int c[]{-2, 5, 7};
    sprawdz(suma(v) == 10 && suma(a) == 60 && suma(c) == 10,
            "suma dla vector, array i tablicy C");
    sprawdz(suma_fragmentu(v, 1, 2) == 5 && suma_fragmentu(v, 4, 0) == 0 &&
                suma_fragmentu(v, 3, 2) == 0,
            "subspan i bezpieczna obsluga zakresu poza danymi");

    std::vector<int> do_zmiany{4, -2, 0, -8};
    wyzeruj_ujemne(do_zmiany);
    sprawdz(do_zmiany == std::vector<int>{4, 0, 0, 0}, "modyfikacja przez span");

    sprawdz(ma_prefiks("cpp20_ranges", "cpp") && !ma_prefiks("cpp20_ranges", "range") &&
                ma_prefiks("tekst", ""),
            "sprawdzanie prefiksu, rowniez pustego");
    sprawdz(ma_sufiks("droid.dat", ".dat") && !ma_sufiks("droid.dat", ".txt") &&
                ma_sufiks(std::string_view{"file.txt.extra", 8}, ".txt"),
            "sprawdzanie sufiksu");

    const std::string tekst = "miasto=Gdansk";
    const std::string_view fragment = fragment_po_separatorze(tekst, '=');
    sprawdz(fragment == "Gdansk", "fragment po separatorze bez kopiowania");
    sprawdz(fragment_po_separatorze("klucz=wartosc=extra", '=') == "wartosc=extra" &&
                fragment_po_separatorze("koniec=", '=') == "",
            "pierwszy separator i pusty fragment koncowy");
    sprawdz(fragment_po_separatorze("bez-separatora", '=').empty(), "brak separatora");

    std::cout << "Wynik: " << zaliczone << '/' << wszystkie << '\n';
    return 0;
}
