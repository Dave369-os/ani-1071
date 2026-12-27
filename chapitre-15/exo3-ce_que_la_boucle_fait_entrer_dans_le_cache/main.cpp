#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Champ {
    string nom;
    long long taille;
};

bool contient(const vector<string>& noms, const string& nom) {
    for (const string& element : noms) {
        if (element == nom) {
            return true;
        }
    }
    return false;
}

int main() {
    long long elements;
    long long ligneCache;
    cin >> elements >> ligneCache;

    int nombreChamps;
    cin >> nombreChamps;

    vector<Champ> champs;
    long long tailleElement = 0;

    for (int i = 0; i < nombreChamps; ++i) {
        Champ champ;
        cin >> champ.nom >> champ.taille;
        champs.push_back(champ);
        tailleElement += champ.taille;
    }

    int nombreBoucles;
    cin >> nombreBoucles;

    string ligne;
    getline(cin, ligne); // Termine la ligne contenant nombreBoucles.

    long long totalStructure = 0;
    long long totalParallele = 0;

    for (int i = 1; i <= nombreBoucles; ++i) {
        getline(cin, ligne);

        vector<string> nomsLus;
        string mot;

        // Découpe la ligne en noms séparés par des espaces ou des tabulations.
        for (char caractere : ligne) {
            if (caractere == ' ' || caractere == '\t' || caractere == '\r') {
                if (!mot.empty()) {
                    nomsLus.push_back(mot);
                    mot.clear();
                }
            } else {
                mot += caractere;
            }
        }
        if (!mot.empty()) {
            nomsLus.push_back(mot);
        }

        long long tailleUtileParElement = 0;
        for (const Champ& champ : champs) {
            if (contient(nomsLus, champ.nom)) {
                tailleUtileParElement += champ.taille;
            }
        }

        long long utiles = elements * tailleUtileParElement;
        long long structure = elements * tailleElement;
        long long parallele = utiles;
        long long rapport = 0;

        if (parallele != 0) {
            rapport = structure * 100 / parallele;
        }

        cout << i << ' ' << utiles << ' ' << structure << ' '
             << parallele << ' ' << rapport << '\n';

        totalStructure += structure;
        totalParallele += parallele;
    }

    cout << "STRUCTURE " << totalStructure << '\n';
    cout << "PARALLELE " << totalParallele << '\n';

    return 0;
}