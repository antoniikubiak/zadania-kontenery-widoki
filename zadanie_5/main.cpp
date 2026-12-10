#include <cstddef>
#include <iostream>
#include <ranges>
#include <string>
#include <vector>

std::vector<long long> sygnatury_droidow(std::size_t ile, std::size_t& wykonane_kalibracje) {
    // TODO: wyzeruj licznik i zbuduj potok:
    // iota(1LL) | filter(parzysty i niepodzielny przez 3)
    //        | transform(inkrementuj licznik i zwroc kwadrat) | take(ile).
    // Zbierz widok do vectora. Licznik mierzy wykonane transformacje.
    (void)ile;
    (void)wykonane_kalibracje;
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
    std::size_t wykonane = 99;
    const auto sygnatury = sygnatury_droidow(4, wykonane);
    sprawdz(sygnatury == std::vector<long long>{4, 16, 64, 100},
            "filtrowanie numerow i obliczanie sygnatur");
    sprawdz(wykonane == sygnatury.size(),
            "leniwosc: transformacja tylko dla pobranych droidow");

    wykonane = 99;
    sprawdz(sygnatury_droidow(1, wykonane) == std::vector<long long>{4} && wykonane == 1,
            "take ogranicza liczbe obliczen");
    wykonane = 99;
    sprawdz(sygnatury_droidow(0, wykonane).empty() && wykonane == 0,
            "pusty wynik nie uruchamia transformacji");

    std::cout << "Wynik: " << zaliczone << '/' << wszystkie << '\n';
    return 0;
}
