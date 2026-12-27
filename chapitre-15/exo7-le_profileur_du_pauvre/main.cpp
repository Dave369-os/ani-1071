#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Bloc {
    string nom;
    long long appels;
    long long total;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long N;
    if (!(cin >> N)) return 0;

    vector<Bloc> blocs;
    long long totalGeneral = 0;

    for (long long i = 0; i < N; i++) {
        string nom;
        long long duree;
        cin >> nom >> duree;

        totalGeneral += duree;

        int indice = -1;
        for (int j = 0; j < (int)blocs.size(); j++) {
            if (blocs[j].nom == nom) {
                indice = j;
                break;
            }
        }

        if (indice == -1) {
            Bloc b;
            b.nom = nom;
            b.appels = 1;
            b.total = duree;
            blocs.push_back(b);
        } else {
            blocs[indice].appels++;
            blocs[indice].total += duree;
        }
    }

    // Tri par total decroissant.
    // On n'echange que si le suivant est strictement plus grand :
    // a egalite, l'ordre de premiere rencontre est conserve.
    for (int i = 0; i < (int)blocs.size(); i++) {
        for (int j = 0; j + 1 < (int)blocs.size() - i; j++) {
            if (blocs[j + 1].total > blocs[j].total) {
                Bloc temporaire = blocs[j];
                blocs[j] = blocs[j + 1];
                blocs[j + 1] = temporaire;
            }
        }
    }

    long long affiches = blocs.size();
    if (affiches > 5) affiches = 5;

    long long totalTete = 0;

    for (long long i = 0; i < affiches; i++) {
        long long moyen = blocs[i].total / blocs[i].appels;
        long long part = 0;
        if (totalGeneral != 0) {
            part = blocs[i].total * 100 / totalGeneral;
        }

        totalTete += blocs[i].total;

        cout << blocs[i].nom << ' '
             << blocs[i].appels << ' '
             << blocs[i].total << ' '
             << moyen << ' '
             << part << '\n';
    }

    long long tete = 0;
    if (totalGeneral != 0) {
        tete = totalTete * 100 / totalGeneral;
    }

    cout << "TOTAL " << totalGeneral << '\n';
    cout << "TETE " << tete << '\n';

    return 0;
}