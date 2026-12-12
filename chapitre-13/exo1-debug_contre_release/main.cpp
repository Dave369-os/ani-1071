#include <iostream>
#include <string>
#include <vector>

int main() {
    int n;
    std::cin >> n;

    long long ecart_total = 0;
    int a_mesurer = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom;
        long long debug_taille, release_taille;
        long long debug_vitesse, release_vitesse;
        std::cin>>nom>>debug_taille>>release_taille>>debug_vitesse>>release_vitesse;

        long long ecart = debug_taille - release_taille;
        ecart_total += ecart;

        long long rapport_tailles = 0;
        if (debug_taille != 0 && release_taille != 0) {
            rapport_tailles = debug_taille * 100 / release_taille;
        }

        long long rapport_vitesses = 0;
        if (debug_vitesse != 0) {
            rapport_vitesses = release_vitesse * 100 / debug_vitesse;
        }

        if (rapport_vitesses != 100) {
            a_mesurer++;
        }

        std::cout<<nom<<' '<<ecart <<' '<<rapport_tailles<<' '<<rapport_vitesses<< '\n';
    }

    std::cout<<"ECART TOTAL "<<ecart_total<<'\n';
    std::cout<<"A MESURER EN RELEASE "<<a_mesurer<<'\n';
    return 0;
}