#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string repertoireLancement;
    int pathContientCompilateur = 0;
    std::cin>>repertoireLancement>>pathContientCompilateur;


    int nbFichiers = 0;
    std::cin>>nbFichiers;

    std::vector<std::string> nomsFichiers;
    bool aExe = false;
    bool aDll = false;
    bool aDonnee = false;
    bool aModeEmploi = false;

    for (int i = 0; i < nbFichiers; i++) {
        std::string nom;
        std::string categorie;
        std::cin>>nom>>categorie;

        nomsFichiers.push_back(nom);

        if (categorie == "EXE") {
            aExe = true;
        } else if (categorie == "DLL") {
            aDll = true;
        } else if (categorie == "DONNEE") {
            aDonnee = true;
        } else if (categorie == "MODE_EMPLOI") {
            aModeEmploi = true;
        }
    }

    int categoriesManquantes = 0;
    if (!aExe) categoriesManquantes++;
    if (!aDll) categoriesManquantes++;
    if (!aDonnee) categoriesManquantes++;
    if (!aModeEmploi) categoriesManquantes++;

    int nbBibliotheques = 0;
    std::cin>>nbBibliotheques;

    int bibliothequesIntrouvables = 0;
    for (int i = 0; i < nbBibliotheques; i++) {
        std::string biblio;
        std::cin>>biblio;


        if (pathContientCompilateur == 1) {
            continue;
        }

        bool trouvee = false;
        for (int j = 0; j < (int)nomsFichiers.size(); j++) {
            if (nomsFichiers[j] == biblio) {
                trouvee = true;
                break;
            }
        }
        if (!trouvee) {
            bibliothequesIntrouvables++;
        }
    }

    int nbRessources = 0;
    std::cin>>nbRessources;

    int ressourcesIntrouvables = 0;
    for (int i = 0; i < nbRessources; i++) {
        std::string ressource;
        std::cin>>ressource;

        bool trouvee = false;
        for (int j = 0; j < (int)nomsFichiers.size(); j++) {
            if (nomsFichiers[j] == ressource) {
                trouvee = true;
                break;
            }
        }
        if (!trouvee) {
            ressourcesIntrouvables++;
        }
    }

    std::cout<<"CATEGORIES "<<categoriesManquantes<<'\n';
    std::cout<<"BIBLIOTHEQUES "<<bibliothequesIntrouvables<<'\n';
    std::cout<<"RESSOURCES "<<ressourcesIntrouvables<<'\n';

    if (categoriesManquantes > 0) {
        std::cout<<"VERDICT CATEGORIES"<<'\n';
    } else if (bibliothequesIntrouvables > 0) {
        std::cout<<"VERDICT BIBLIOTHEQUES"<<'\n';
    } else if (ressourcesIntrouvables > 0) {
        std::cout<<"VERDICT RESSOURCES"<<'\n';
    } else {
        std::cout<<"VERDICT LIVRABLE"<<'\n';
    }

    return 0;
}