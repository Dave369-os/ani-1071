#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    string couloir;
    cin >> couloir;

    int x0, demi, v, n;
    cin >> x0 >> demi >> v >> n;

    int L = (int)couloir.size();

    // On fait les 2 simulations : 0 = TRONQUE, 1 = PLANCHER
    for (int mode = 0; mode < 2; mode++) {
        int x = x0;
        int sortie = 0;
        int arrets = 0;

        for (int pas = 0; pas < n; pas++) {
            x = x - v;
            int bord = x - demi;

            // 1. Calcul de la case c
            int c;
            if (mode == 0) {
                // TRONQUE : division C++ -> vers zéro
                // -100 / 1000 = 0
                c = bord / 1000;
            } else {
                // PLANCHER : plus grand entier <= bord / 1000
                // -100 -> -1, -1000 -> -1, -1001 -> -2
                if (bord >= 0) {
                    c = bord / 1000;
                } else {
                    c = - ((-bord + 999) / 1000);
                }
            }

            // 2. Est-ce un mur ?
            // hors couloir = mur, ou # dans le couloir
            bool estMur = false;
            if (c < 0 || c >= L) {
                estMur = true;
            } else if (couloir[c] == '#') {
                estMur = true;
            }

            if (estMur) {
                x = (c + 1) * 1000 + demi;
                arrets++;
                // on recalcule le bord après l'arrêt
                bord = x - demi;
            }

            // 3. Sortie : après l'arrêt, si le bord est encore négatif
            if (bord < 0) {
                int s = 0 - bord;
                if (s > sortie) sortie = s;
            }
        }

        if (mode == 0) {
            cout << "TRONQUE " << x << " SORTIE " << sortie << " ARRETS " << arrets << endl;
        } else {
            cout << "PLANCHER " << x << " SORTIE " << sortie << " ARRETS " << arrets << endl;
        }
    }

    return 0;
}