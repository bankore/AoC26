#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <set>

// Izracuna vrednost po enem pritisku gumba.
long long pritisni(long long vrednost, std::string gumb) {

    if (gumb == "[bksp]") {
        return vrednost / 10;
    }

    if (gumb == "[oct]") {
        std::stringstream ss;
        ss << std::oct << vrednost;

        return std::stoll(ss.str());
    }

    // Odstranimo oglata oklepaja.
    std::string ukaz = gumb.substr(1, gumb.size() - 2);

    if (ukaz[0] == '*') {
        long long faktor = std::stoll(ukaz.substr(1));
        return vrednost * faktor;
    }

    if (ukaz[0] == '/') {
        long long delitelj = std::stoll(ukaz.substr(1));
        return vrednost / delitelj;
    }

    // Zamenjava stevke, na primer 0->8.
    if (ukaz.find("->") != std::string::npos) {
        char stara = ukaz[0];
        char nova = ukaz[3];

        std::string zapis = std::to_string(vrednost);

        for (char& crka : zapis) {
            if (crka == stara) {
                crka = nova;
            }
        }

        return std::stoll(zapis);
    }

    // Preostali gumbi dodajo stevke na konec.
    std::string zapis = std::to_string(vrednost) + ukaz;
    return std::stoll(zapis);
}

int main() {
    std::ifstream datoteka("input.txt");

    if (!datoteka) {
        std::cout << "Ne najdem input.txt.\n";
        return 1;
    }

    std::vector<std::string> gumbi;
    std::string gumb;

    while (datoteka >> gumb) {
        gumbi.push_back(gumb);
    }

    // Set vsako razlicno vrednost shrani samo enkrat.
    std::set<long long> rezultati;
    rezultati.insert(0);

    for (std::string prvi : gumbi) {
        long long poPrvem = pritisni(0, prvi);
        rezultati.insert(poPrvem);

        for (std::string drugi : gumbi) {
            long long poDrugem = pritisni(poPrvem, drugi);
            rezultati.insert(poDrugem);

            for (std::string tretji : gumbi) {
                long long poTretjem = pritisni(poDrugem, tretji);
                rezultati.insert(poTretjem);
            }
        }
    }

    long long vsota = 0;

    for (long long stevilo : rezultati) {
        vsota += stevilo;
    }

    std::cout << "Stevilo razlicnih vrednosti: "
              << rezultati.size() << "\n";

    std::cout << "Vsota: " << vsota << "\n";

    return 0;
}