#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>


int main() {
    std::ifstream datoteka("input.txt");

    std::vector<int> stevila;
    int x;

    while (datoteka >> x) {
        stevila.push_back(x);
    }

    if (stevila.empty()) {
    std::cout << "Ni prebranih stevil. Preveri input.txt.\n";
    return 1;
}

    std::sort(stevila.begin(), stevila.end());

    // for (int x : stevila) {
    // std::cout << x << " ";}

    int max1 = 0, max2 = 0, max3 = 0;
    int id1 = 0, id2 = 0, id3 = 0;

    int min1 = stevila.size() + 1;
    int min2 = stevila.size() + 1;
    int min3 = stevila.size() + 1;

    int najmanj1 = 0, najmanj2 = 0, najmanj3 = 0;

    int stevec = 1;

    for(int i = 1; i < stevila.size(); i++) {
        if (stevila[i] == stevila[i - 1]){
            stevec++;
        }
        else {
            std::cout << stevila[i - 1] << " se pojavi "
                      << stevec << "-krat.\n";

            int stevilo = stevila[i - 1];
            if (stevec > max1) {
        max3 = max2;
        id3 = id2;

        max2 = max1;
        id2 = id1;

        max1 = stevec;
        id1 = stevilo;
        }
        else if (stevec > max2) {
        max3 = max2;
        id3 = id2;

        max2 = stevec;
        id2 = stevilo;
        } 
        else if (stevec > max3) {
        max3 = stevec;
        id3 = stevilo;
        }

        if (stevec < min1) {
            min3 = min2;
            najmanj3 = najmanj2;

            min2 = min1;
            najmanj2 = najmanj1;

        min1 = stevec;
        najmanj1 = stevilo;
        }
        else if (stevec < min2) {
        min3 = min2;
        najmanj3 = najmanj2;

        min2 = stevec;
        najmanj2 = stevilo;
        }
        else if (stevec < min3) {
        min3 = stevec;
        najmanj3 = stevilo;
        }

        stevec = 1;
        }
    }
    int stevilo = stevila.back();

    // Izpisemo se zadnjo skupino.
    std::cout << stevila.back() << " se pojavi "
              << stevec << "-krat.\n";


    long long rezultat = 1LL * id1 * id2 * id3;
    std::cout << rezultat << "\n";

    long long rezultat2 = 1LL * najmanj1 * najmanj2 * najmanj3;
    std::cout << "Rezultat drugega dela: " << rezultat2 << "\n";

    return 0;
}

