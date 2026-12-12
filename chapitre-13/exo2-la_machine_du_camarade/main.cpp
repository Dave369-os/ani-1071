#include <iostream>
#include <string>
#include <vector>

bool contient(const std::vector<std::string> &liste, const std::string &nom) {
    for (int i = 0; i < (int)liste.size(); ++i) {
        if (liste[i] == nom) return true;
    }
    return false;
}

int main() {
    int n;
    std::cin>>n;
    std::vector<std::string> demandees(n);
    for (int i = 0; i < n; ++i) std::cin>>demandees[i];

    int m;
    std::cin>>m;
    std::vector<std::string> dossier(m);
    for (int i = 0; i < m; ++i) std::cin>>dossier[i];

    int p;
    std::cin>>p;
    std::vector<std::string> path(p);
    for (int i = 0; i < p; ++i) std::cin>>path[i];

    std::vector<std::string> deja_manquantes;
    int manquantes = 0;

    for (int i = 0; i < n; ++i) {
        std::string nom = demandees[i];
        if (contient(dossier, nom)) {
            std::cout<<nom<<" DOSSIER\n";
        } else if (contient(path, nom)) {
            std::cout<<nom<<" PATH\n";
        } else {
            std::cout<<nom<<" INTROUVABLE\n";
            // Doublon : ne compte qu'une fois
            if (!contient(deja_manquantes, nom)) {
                deja_manquantes.push_back(nom);
                manquantes++;
            }
        }
    }

    std::cout<<"MANQUANTES "<<manquantes << '\n';
    if (manquantes == 0) {
        std::cout<<"VERDICT DEMARRE\n";
    } else {
        std::cout<<"VERDICT 0xC0000135\n";
    }
    return 0;
}