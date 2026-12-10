#include <algorithm>
#include <cstddef>
#include <iostream>
#include <map>
#include <string>
#include <vector>

std::map<std::string, int> zlicz_produkty(const std::vector<std::string>& produkty) {
    // TODO: policz wystąpienia nazw w mapie.
    (void)produkty;
    return {};
}

void usun_krotkie(std::vector<std::string>& produkty, std::size_t min_dlugosc) {
    // TODO: użyj std::erase_if.
    (void)produkty;
    (void)min_dlugosc;
}

std::string najpopularniejszy(const std::map<std::string, int>& licznik) {
    // TODO: zwróć nazwę o największej liczbie wystąpień.
    // Przy remisie wybierz leksykograficznie pierwszą nazwę.
    (void)licznik;
    return {};
}

void usun_niskie_stany(std::map<std::string, int>& stany, int minimum) {
    // TODO: użyj std::erase_if; usuń produkty z liczbą sztuk < minimum.
    (void)stany;
    (void)minimum;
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
    const auto licznik = zlicz_produkty(
        {"chleb", "mleko", "chleb", "jablko", "mleko", "chleb", "jablko"});
    sprawdz(licznik.size() == 3 && licznik.at("chleb") == 3 &&
                licznik.at("mleko") == 2 && licznik.at("jablko") == 2,
            "zliczanie powtorzen");

    std::string klucze;
    for (const auto& [nazwa, ile] : licznik) {
        (void)ile;
        klucze += nazwa + " ";
    }
    sprawdz(klucze == "chleb jablko mleko ", "klucze mapy sa uporzadkowane");

    std::vector<std::string> nazwy{"ryz", "olej", "sol", "makaron", "herbata"};
    usun_krotkie(nazwy, 4);
    sprawdz(nazwy == std::vector<std::string>{"olej", "makaron", "herbata"},
            "usuwanie krotkich nazw bez zmiany kolejnosci");

    const std::map<std::string, int> remis{{"arbuz", 2}, {"banan", 2}, {"kiwi", 1}};
    sprawdz(najpopularniejszy(licznik) == "chleb" && najpopularniejszy(remis) == "arbuz",
            "najpopularniejszy produkt i remis leksykograficzny");
    sprawdz(najpopularniejszy({}).empty(), "brak popularnego produktu dla pustej mapy");

    std::map<std::string, int> stany{{"chleb", 2}, {"mleko", 1}, {"woda", 0}};
    usun_niskie_stany(stany, 2);
    sprawdz(stany == std::map<std::string, int>{{"chleb", 2}},
            "usuwanie niskich stanow przez erase_if");

    std::vector<std::string> puste;
    usun_krotkie(puste, 0);
    usun_niskie_stany(stany, 0);
    sprawdz(puste.empty() && zlicz_produkty({}).empty() && stany.size() == 1,
            "puste dane i progi graniczne");

    std::cout << "Wynik: " << zaliczone << '/' << wszystkie << '\n';
    return 0;
}
