#include <charconv>
#include <cstddef>
#include <iostream>
#include <map>
#include <string>
#include <string_view>
#include <system_error>
#include <system_error>
#include <vector>

struct Pomiar {
    std::string_view miasto;
    int temperatura = 0;
};

struct Statystyka {
    std::size_t liczba = 0;
    long long suma = 0;
    int minimum = 0;
    int maksimum = 0;
};

std::vector<std::string_view> podziel(std::string_view tekst, char separator) {
    // TODO: zwróć widoki na wszystkie pola, także puste pola końcowe.
    (void)tekst;
    (void)separator;
    return {};
}

bool parsuj_pomiar(std::string_view wiersz, Pomiar& wynik) {
    // TODO: sprawdź format i sparsuj całe pole liczbowe przez std::from_chars.
    (void)wiersz;
    (void)wynik;
    return false;
}

std::map<std::string, Statystyka> agreguj_pomiary(const std::vector<std::string>& wiersze) {
    // TODO: parsuj każdy wiersz i pomijaj błędne.
    // Klucze mapy muszą posiadać kopie nazw miast (nie string_view).
    // Pierwszy pomiar miasta inicjalizuje minimum/maksimum; aktualizuj też licznik i sumę.
    (void)wiersze;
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
    const auto pola = podziel("Gdansk;-3;wiatr", ';');
    sprawdz(pola.size() == 3 && pola[0] == "Gdansk" && pola[1] == "-3" && pola[2] == "wiatr",
            "podzial wiersza na pola");
    const auto puste = podziel("a;", ';');
    sprawdz(puste.size() == 2 && puste[0] == "a" && puste[1].empty(),
            "zachowanie pustego pola na koncu");
    const auto pusty_wiersz = podziel("", ';');
    sprawdz(pusty_wiersz.size() == 1 && pusty_wiersz[0].empty(),
            "pusty wiersz to jedno puste pole");

    const std::string wiersz = "Gdansk;-3";
    Pomiar pomiar;
    sprawdz(parsuj_pomiar(wiersz, pomiar) && pomiar.miasto == "Gdansk" &&
                pomiar.temperatura == -3,
            "poprawny pomiar ujemny");
    sprawdz(!parsuj_pomiar("Gdansk", pomiar) && !parsuj_pomiar(";-3", pomiar),
            "odrzucenie niepelnej i pustej nazwy");
    sprawdz(!parsuj_pomiar("Gdansk;-3;deszcz", pomiar) &&
                !parsuj_pomiar("Gdansk;3x", pomiar) &&
                !parsuj_pomiar("Gdansk;999999999999999999999", pomiar) &&
                !parsuj_pomiar("Gdansk;", pomiar) &&
                !parsuj_pomiar("Gdansk; 3", pomiar) &&
                !parsuj_pomiar("Gdansk;+3", pomiar),
            "odrzucenie nadmiarowych pol, spacji i blednych liczb");
    Pomiar bez_zmian{"Oslo", 42};
    sprawdz(!parsuj_pomiar("Oslo;x", bez_zmian) &&
                bez_zmian.miasto == "Oslo" && bez_zmian.temperatura == 42,
            "blad parsowania nie zmienia wyniku");

    const std::vector<std::string> dane{
        "Gdansk;-3", "Warszawa;10", "Gdansk;5", "Gdansk;blad", "Warszawa;-2"};
    const auto raport = agreguj_pomiary(dane);
    sprawdz(raport.size() == 2 && raport.at("Gdansk").liczba == 2 &&
                raport.at("Gdansk").suma == 2 && raport.at("Gdansk").minimum == -3 &&
                raport.at("Gdansk").maksimum == 5,
            "agregacja liczby, sumy i ekstremow miasta");
    sprawdz(raport.at("Warszawa").liczba == 2 && raport.at("Warszawa").suma == 8 &&
                raport.at("Warszawa").minimum == -2 && raport.at("Warszawa").maksimum == 10,
            "niezalezne statystyki i wlasnosc kluczy mapy");
    const auto raport_po_zniszczeniu_zrodla = [] {
        std::vector<std::string> lokalne{"Krakow;-4"};
        return agreguj_pomiary(lokalne);
    }();
    sprawdz(raport_po_zniszczeniu_zrodla.at("Krakow").minimum == -4,
            "raport nie przechowuje wiszacych string_view");
    sprawdz(agreguj_pomiary({"bledne", ";", "Oslo;x"}).empty(),
            "pominiecie wszystkich niepoprawnych wierszy");

    std::cout << "Wynik: " << zaliczone << '/' << wszystkie << '\n';
    return 0;
}
