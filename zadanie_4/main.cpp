#include <algorithm>
#include <cstddef>
#include <functional>
#include <iostream>
#include <ranges>
#include <string>
#include <vector>

struct Wedrowiec {
    std::string imie;
    double punkty;
};

void sortuj_po_punktach(std::vector<Wedrowiec>& druzyna) {
    // TODO: sortuj malejąco z projekcją na Wedrowiec::punkty.
    (void)druzyna;
}

std::vector<std::string> najlepsi(const std::vector<Wedrowiec>& druzyna,
                                  double prog,
                                  std::size_t limit) {
    // TODO: załóż, że drużyna jest posortowana; zbuduj filter | transform | take.
    (void)druzyna;
    (void)prog;
    (void)limit;
    return {};
}

std::vector<std::string> ponizej_progu(const std::vector<Wedrowiec>& druzyna, double prog) {
    // TODO: potok filter | transform; zachowaj kolejność z wejściowego zakresu.
    (void)druzyna;
    (void)prog;
    return {};
}

std::vector<std::string> odwrocony_ranking(const std::vector<Wedrowiec>& druzyna) {
    // TODO: użyj views::reverse i views::transform.
    (void)druzyna;
    return {};
}

int policz_ponizej_progu(const std::vector<Wedrowiec>& druzyna, double prog) {
    // TODO: użyj std::ranges::count_if.
    (void)druzyna;
    (void)prog;
    return 0;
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
    std::vector<Wedrowiec> druzyna{{"Frodo", 4.5}, {"Sam", 2.0}, {"Aragorn", 5.0},
                                   {"Legolas", 3.0}, {"Gimli", 2.5}, {"Gandalf", 4.0}};
    sortuj_po_punktach(druzyna);
    sprawdz(druzyna.front().imie == "Aragorn" && druzyna.back().punkty == 2.0,
            "ranking druzyny wedlug punktow gotowosci");

    const auto gotowi = najlepsi(druzyna, 3.0, 2);
    sprawdz(gotowi == std::vector<std::string>{"Aragorn", "Frodo"},
            "pierwsi gotowi wedrowcy z potoku i limitem");
    sprawdz(najlepsi(druzyna, 3.0, 10) ==
                std::vector<std::string>{"Aragorn", "Frodo", "Gandalf", "Legolas"},
            "wynik rowny progowi jest zaliczany");
    sprawdz(najlepsi(druzyna, 3.0, 0).empty() && najlepsi({}, 3.0, 3).empty(),
            "limit zero i pusty wynik");
    sprawdz(ponizej_progu(druzyna, 3.0) == std::vector<std::string>{"Gimli", "Sam"},
            "drugi potok zachowuje kolejnosc druzyny");
    sprawdz(odwrocony_ranking(druzyna) ==
                std::vector<std::string>{"Sam", "Gimli", "Legolas", "Gandalf", "Frodo", "Aragorn"},
            "widok reverse bez sortowania kopii");
    sprawdz(policz_ponizej_progu(druzyna, 3.0) == 2,
            "count_if i granica progu gotowosci");
    sprawdz(ponizej_progu({}, 3.0).empty() && odwrocony_ranking({}).empty(),
            "puste zakresy dla potokow");

    std::cout << "Wynik: " << zaliczone << '/' << wszystkie << '\n';
    return 0;
}
