#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Objet {
    string nom;
    long long compteur;
};

int trouverObjet(const vector<Objet>& objets, const string& nom) {
    for (int i = 0; i < static_cast<int>(objets.size()); ++i) {
        if (objets[i].nom == nom) {
            return i;
        }
    }
    return -1;
}

int main() {
    int nombreGestes;
    cin >> nombreGestes;

    vector<Objet> objets;

    for (int i = 0; i < nombreGestes; ++i) {
        string geste;
        cin >> geste;

        if (geste == "CREER") {
            string a;
            cin >> a;

            int index = trouverObjet(objets, a);
            if (index == -1) {
                objets.push_back({a, 1});
            } else {
                // Une seconde création ajoute une référence à l'objet existant.
                ++objets[index].compteur;
            }
        } else if (geste == "TIENT" || geste == "LACHE") {
            string a, b;
            cin >> a >> b;

            int indexA = trouverObjet(objets, a);
            int indexB = trouverObjet(objets, b);

            // Si l'un des objets est inconnu, le geste entier est ignoré.
            if (indexA != -1 && indexB != -1) {
                if (geste == "TIENT") {
                    ++objets[indexB].compteur;
                } else if (objets[indexB].compteur > 0) {
                    --objets[indexB].compteur;
                }
            }
        } else if (geste == "SORT") {
            string a;
            cin >> a;

            int index = trouverObjet(objets, a);
            if (index != -1 && objets[index].compteur > 0) {
                --objets[index].compteur;
            }
        }
    }

    long long fuites = 0;
    long long perdus = 0;

    for (const Objet& objet : objets) {
        if (objet.compteur == 0) {
            cout << objet.nom << " " << objet.compteur << " LIBERE\n";
        } else {
            cout << objet.nom << " " << objet.compteur << " FUITE\n";
            ++fuites;
            perdus += objet.compteur;
        }
    }

    cout << "FUITES " << fuites << '\n';
    cout << "PERDUS " << perdus << '\n';

    return 0;
}