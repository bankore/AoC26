#include <iostream>
#include <fstream>
#include <string>
#include <vector>




int main() {
    
    std::ifstream datoteka("input.txt");

    if(!datoteka) {
        std::cout << "Inout-a ni.\n";
        return 1 ;
    }

    std::vector<std::string> mapa;
    std::string vrstica;

    while (std::getline(datoteka, vrstica)) {
        mapa.push_back(vrstica);
    }

    int stVrstic = mapa.size();
    int stStolpcev = mapa[0].size();

    int kvadrati = 0;

    /*for(int v{0}; v < stVrstic; v++) {
        for(int s{0}; s < stStolpcev; s++) {
            if(mapa[v][s] == '#') {
                for(int d = 1; s - d >=0 && v + d < stVrstic; d++) {
                    if (mapa[v][s - d] == '#' &&
                        mapa[v + d][s] == '#' &&
                        mapa[v + d][s - d] == '#') {
                        kvadrati++;
                    }
                for(int d = 1; s - d >=0 && v + d < stVrstic; d++) {
                    if (mapa[v][s] == '#' &&
                        mapa[v + b][s + a] == '#' &&
                        mapa[v + a + b][s + a - b] == '#' &&
                        mapa[v + a][s - b] == '#') {
                        kvadrati++;
                    }
                }
            }
        }
    }*/

    for(int v = 0; v < stVrstic; v++) {
        for(int s = 0; s < stStolpcev; s++) {
            if(mapa[v][s] == '#') {
                for (int a = 1; s + a < stStolpcev && v + a < stVrstic; a++) {
                    for (int b = 0; s - b >= 0 && v + a + b < stVrstic; b++) {
                        if(mapa[v + b][s + a] == '#' &&
                            mapa[v + a + b][s + a - b] == '#' &&
                            mapa[v + a][s - b] == '#') {
                                kvadrati++;
                            }
                    }
                } 
            }
        }
    }

    std::cout << "Stevilo kvadratov: " << kvadrati << "\n";

    return 0;
}