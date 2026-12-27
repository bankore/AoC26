#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <set>
#include <vector>

int main() {
    std::ifstream datoteka("input.txt");

    if (!datoteka) {
        std::cout << "Ne najdem input.txt.\n";
        return 1;
    }

    std::map<int, std::set<int>> povezave;
    std::set<int> preostale;
    std::string vrstica;

    // Preberemo povezave.
    while (std::getline(datoteka, vrstica)) {

        // Locila zamenjamo s presledki.
        for (char& znak : vrstica) {
            if (znak == '-' || znak == ',') {
                znak = ' ';
            }
        }

        std::stringstream ss(vrstica);
        int lucka;
        int sosed;

        if (!(ss >> lucka)) {
            continue;
        }

        preostale.insert(lucka);

        while (ss >> sosed) {
            // Vsaka povezava velja v obe smeri.
            povezave[lucka].insert(sosed);
            povezave[sosed].insert(lucka);

            preostale.insert(sosed);
        }
    }

    if (preostale.empty()) {
        std::cout << "Ni prebranih luck.\n";
        return 1;
    }

    // Odstranjujemo zunanje plasti mreze.
    while (preostale.size() > 1) {
        std::vector<int> rob;

        for (int lucka : preostale) {
            int steviloSosedov = 0;

            for (int sosed : povezave[lucka]) {
                if (preostale.count(sosed) > 0) {
                    steviloSosedov++;
                }
            }

            if (steviloSosedov < 4) {
                rob.push_back(lucka);
            }
        }

        // Preverimo, da lahko nadaljujemo proti enemu srediscu.
        if (rob.empty() || rob.size() == preostale.size()) {
            std::cout << "Mreza nima enega sredisca ali ni pravilna.\n";
            return 1;
        }

        // Sele po pregledu odstranimo celoten rob.
        for (int lucka : rob) {
            preostale.erase(lucka);
        }
    }

    // V zbirki je ostala samo sredinska lucka.
    for (int lucka : preostale) {
        std::cout << "Sredinska lucka: " << lucka << "\n";
    }

    return 0;
}