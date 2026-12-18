#include <iostream>

using namespace std;

int main() {
    int K, D, n;
    cin >> K >> D >> n;

    int coyote = 0;
    int volRestant = 0;
    int sauts = 0;
    int refus = 0;

    for (int pas = 1; pas <= n; pas++) {
        char sol;
        int touche;
        cin >> sol >> touche;

        // 1. En plein saut : VOL, on ignore tout
        if (volRestant > 0) {
            cout << pas << " VOL" << endl;
            volRestant--;
            continue;
        }

        // 2. Mise à jour du coyote
        bool auSol = (sol == 'S');
        if (auSol) {
            coyote = K;
        } else {
            if (coyote > 0) coyote--;
        }

        // 3. Touche ?
        if (touche == 1 && (auSol || coyote > 0)) {
            cout << pas << " SAUTE" << endl;
            sauts++;
            coyote = 0;
            volRestant = D; // les D pas suivants seront VOL
        } else if (touche == 1) {
            cout << pas << " REFUSE" << endl;
            refus++;
        } else {
            if (auSol) {
                cout << pas << " SOL" << endl;
            } else {
                cout << pas << " CHUTE" << endl;
            }
        }
    }

    cout << "SAUTS " << sauts << " REFUS " << refus << endl;
    return 0;
}