#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    int nbFichiers = 0;
    cin>>nbFichiers;

    long long tailleTotale = 0;

    bool aExe = false;
    bool aDll = false;
    bool aDonnee = false;
    bool aModeEmploi = false;

    bool exeEnDebug = false;

    for (int i = 0; i < nbFichiers; i++) {
        string nom;
        string categorie;
        long long taille = 0;
        int config = 0;

        cin>>nom>>categorie>>taille>>config;

        tailleTotale += taille;

        if (categorie == "EXE") {
            aExe = true;

            if (config == 0) {
                exeEnDebug = true;
            }
        } else if (categorie == "DLL") {
            aDll = true;
        } else if (categorie == "DONNEE") {
            aDonnee = true;
        } else if (categorie == "MODE_EMPLOI") {
            aModeEmploi = true;
        }
    }

    int manquantes = 0;

    if (!aExe) {
        cout<<"MANQUE EXE" << '\n';
        manquantes++;
    }
    if (!aDll) {
        cout<<"MANQUE DLL" << '\n';
        manquantes++;
    }
    if (!aDonnee) {
        cout<<"MANQUE DONNEE" << '\n';
        manquantes++;
    }
    if (!aModeEmploi) {
        cout<<"MANQUE MODE_EMPLOI" << '\n';
        manquantes++;
    }

    cout<<"TAILLE "<<tailleTotale<<'\n';
    cout<<"MANQUANTES "<<manquantes<<'\n';

    // 3. Le verdict, dans le bon ordre de test
    if (manquantes > 0) {
        cout<<"VERDICT INCOMPLET"<<'\n';
    } else if (exeEnDebug) {
        cout<<"VERDICT DEBUG"<<'\n';
    } else {
        cout<<"VERDICT COMPLET"<<'\n';
    }

    return 0;
}