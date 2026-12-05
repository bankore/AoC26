#include <iostream>
#include <fstream>
#include <string>


int main() {

    std::ifstream datoteka("input.txt");
    if (!datoteka) {
        std::cout << "Ne najdem input.txt. \n";
        return 1;
    }

    char ukaz;

    int polozaj = 0;
    int koraki = 0;

    std::string barve = "roygbv";
    std::string program;
    std::string vrstniRedZaMaksKorakov = "rvbgyo";

    while (datoteka >> ukaz) {
        program += ukaz;
    }

    std::string urejenProgram;

    for(char barva : vrstniRedZaMaksKorakov) {
        for (char crka : program) {
        if (crka == barva) {
            urejenProgram += crka;
            }
        }
    }

    for (char ukaz : urejenProgram) {
        polozaj++;
        koraki++;

        if(polozaj == 6) {
            polozaj = 0;
        }

        while (barve[polozaj] != ukaz) {
            polozaj++;
            koraki++;

            if(polozaj == 6) {
                polozaj = 0;
            }
        }
    }

    std::cout << "Skupna razdalja: " << koraki << "\n";

    return 0;
}
