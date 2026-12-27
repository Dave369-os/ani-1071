#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Case {
    long long colonne;
    long long ligne;
    long long disques;
};

int main() {
    long long largeur, hauteur, cote;
    if (!(cin >> largeur >> hauteur >> cote)) return 0;

    long long N;
    cin >> N;

    vector<Case> cases;

    for (long long i = 0; i < N; i++) {
        long long x, y;
        cin >> x >> y;

        long long colonne = 0;
        long long ligne = 0;

        if (cote != 0) {
            colonne = x / cote;
            ligne = y / cote;
        }

        // Chercher si la case existe deja
        int indice = -1;
        for (int j = 0; j < (int)cases.size(); j++) {
            if (cases[j].colonne == colonne && cases[j].ligne == ligne) {
                indice = j;
                break;
            }
        }

        if (indice == -1) {
            Case c;
            c.colonne = colonne;
            c.ligne = ligne;
            c.disques = 1;
            cases.push_back(c);
        } else {
            cases[indice].disques++;
        }
    }

    // Tri par colonne croissante, puis ligne croissante
    for (int i = 0; i < (int)cases.size(); i++) {
        for (int j = i + 1; j < (int)cases.size(); j++) {
            bool echanger = false;

            if (cases[j].colonne < cases[i].colonne) {
                echanger = true;
            } else if (cases[j].colonne == cases[i].colonne &&
                       cases[j].ligne < cases[i].ligne) {
                echanger = true;
            }

            if (echanger) {
                Case temporaire = cases[i];
                cases[i] = cases[j];
                cases[j] = temporaire;
            }
        }
    }

    long long grille = 0;

    for (int i = 0; i < (int)cases.size(); i++) {
        long long k = cases[i].disques;
        long long tests = k * (k - 1) / 2;
        grille += tests;

        cout << "case " << cases[i].colonne << ' '
             << cases[i].ligne << ' '
             << k << ' ' << tests << '\n';
    }

    long long naif = N * (N - 1) / 2;
    long long epargnes = naif - grille;

    cout << "NAIF " << naif << '\n';
    cout << "GRILLE " << grille << '\n';
    cout << "EPARGNES " << epargnes << '\n';

    return 0;
}