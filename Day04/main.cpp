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

    std::string vrstica;
    std::string koda;
    int skupnaCena = 0;

    while (std::getline(datoteka, vrstica)) {
        // std::cout << koda << "\n";
        koda += vrstica;}
        
    for (int dolzina = 1; dolzina <= koda.size(); dolzina++){
            std::string vzorec(dolzina, '?');
            bool ustreza = true;

            for(int i = 0; i < koda.size(); i++){
                if(koda[i] != '?'){
                    int mesto = i % dolzina;

                    if(vzorec[mesto] == '?') {
                        vzorec[mesto] = koda[i];
                    }
                    else if (vzorec[mesto] != koda[i]){
                    ustreza = false;
                    break; 
                    }
                }
            }

            if (ustreza) {
                std::cout << "Najmansa cena: " << dolzina << "\n";
                break;
            }
    }
    

    return 0;



}