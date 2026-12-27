#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Resultat {
    string nom;
    long long agrandissements;
    long long copies;
    long long capaciteFinale;
};

int main() {
    long long insertions;
    long long capaciteInitiale;
    cin >> insertions >> capaciteInitiale;

    int nombreRegles;
    cin >> nombreRegles;

    vector<Resultat> resultats;

    for (int i = 0; i < nombreRegles; ++i) {
        string type;
        cin >> type;

        long long capacite = capaciteInitiale;
        long long elements = 0;
        long long agrandissements = 0;
        long long copies = 0;
        long long pas = 0;
        string nom;

        if (type == "DOUBLE") {
            nom = "DOUBLE";
        } else {
            cin >> pas;
            nom = "PAS" + to_string(pas);
        }

        for (long long j = 0; j < insertions; ++j) {
            if (elements == capacite) {
                if (type == "DOUBLE") {
                    capacite = (capacite == 0) ? 1 : capacite * 2;
                } else {
                    if (pas == 0) {
                        break;
                    }
                    capacite += pas;
                }

                ++agrandissements;
                copies += elements;
            }

            ++elements;
        }

        resultats.push_back({nom, agrandissements, copies, capacite});
    }

    long long plusPetit = resultats[0].copies;
    long long plusGrand = resultats[0].copies;

    for (const Resultat& resultat : resultats) {
        cout << resultat.nom << ' '
             << resultat.agrandissements << ' '
             << resultat.copies << ' '
             << resultat.capaciteFinale << '\n';

        if (resultat.copies < plusPetit) {
            plusPetit = resultat.copies;
        }
        if (resultat.copies > plusGrand) {
            plusGrand = resultat.copies;
        }
    }

    cout << "MOINS DE COPIES " << plusPetit << '\n';

    long long rapport = 0;
    if (plusPetit != 0) {
        rapport = (plusGrand * 100) / plusPetit;
    }

    cout << "RAPPORT " << rapport << '\n';

    return 0;
}