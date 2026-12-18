#include <iostream>
#include <string>
using namespace std;

int main() {
    int I, G, n;
    cin >> I >> G >> n;

    string meilleurNom = "";
    int meilleureHauteur = -1;

    for (int s = 0; s < n; s++) {
        string nom;
        string touches;
        cin >> nom >> touches;

        int hauteur = 0;
        int vitesse = 0;
        bool pose = true;
        int maxHauteur = 0;
        int sauts = 0;

        // Un chiffre = un pas
        for (int p = 0; p < (int)touches.size(); p++) {
            char t = touches[p];
            bool enfoncee = (t == '1');

            // 1. Saut : seulement si posé et touche enfoncée
            if (enfoncee && pose) {
                vitesse = I;
                sauts++;
            }
            // 2. Sinon, coupe : touche relâchée et il monte
            else if (!enfoncee && vitesse > 0) {
                vitesse = vitesse / 2;
            }

            // 3. Gravité
            vitesse = vitesse - G;

            // 4. Hauteur
            hauteur = hauteur + vitesse;

            // 5. Atterrissage
            if (hauteur <= 0) {
                hauteur = 0;
                vitesse = 0;
                pose = true;
            } else {
                pose = false;
            }

            // 6. Max
            if (hauteur > maxHauteur) {
                maxHauteur = hauteur;
            }
        }

        cout << nom << " HAUTEUR " << maxHauteur << " SAUTS " << sauts << endl;

        // PLUS HAUT : premier en cas d'égalité -> on change que si >
        if (maxHauteur > meilleureHauteur) {
            meilleureHauteur = maxHauteur;
            meilleurNom = nom;
        }
    }

    if (n == 0) {
        cout << "PLUS HAUT AUCUN" << endl;
    } else {
        cout << "PLUS HAUT " << meilleurNom << endl;
    }

    return 0;
}