#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {
    int W, H;
    cin >> W >> H;

    vector<string> grille(H);
    for (int i = 0; i < H; i++) cin >> grille[i];

    vector<string> boite(4);
    for (int i = 0; i < 4; i++) cin >> boite[i];

    int r, x, y;
    cin >> r >> x >> y;

    int n;
    cin >> n;
    vector<string> actions(n);
    for (int i = 0; i < n; i++) cin >> actions[i];

    // Cases de base de la pièce
    vector<int> base_cx, base_cy;
    for (int cy = 0; cy < 4; cy++) {
        for (int cx = 0; cx < 4; cx++) {
            if (boite[cy][cx] == 'X') {
                base_cx.push_back(cx);
                base_cy.push_back(cy);
            }
        }
    }

    r = r % 4;

    // Renvoie les cases pour une rotation donnée
    auto casesPour = [&](int rot, vector<int> &out_cx, vector<int> &out_cy) {
        out_cx = base_cx;
        out_cy = base_cy;
        for (int k = 0; k < rot; k++) {
            for (int i = 0; i < 4; i++) {
                int old_cx = out_cx[i];
                int old_cy = out_cy[i];
                out_cx[i] = 3 - old_cy;
                out_cy[i] = old_cx;
            }
        }
    };

    // Collision pour une rotation, un x et un y
    auto enCollision = [&](int rot, int px, int py) -> bool {
        vector<int> cxs, cys;
        casesPour(rot, cxs, cys);
        for (int i = 0; i < 4; i++) {
            int col = px + cxs[i];
            int row = py + cys[i];
            if (col < 0 || col >= W) return true;
            if (row >= H) return true;
            if (row >= 0 && grille[row][col] == '#') return true;
        }
        return false;
    };

    int secours = 0;

    for (int i = 0; i < n; i++) {
        string a = actions[i];

        if (a == "R") {
            int nouvelle_r = (r + 1) % 4;
            bool ok = false;
            int decalage = 0;
            string ou = "";

            // Ordre : 0 DIRECT, -1 GAUCHE, +1 DROITE
            int essais[3] = {0, -1, 1};
            string noms[3] = {"DIRECT", "GAUCHE", "DROITE"};

            for (int e = 0; e < 3; e++) {
                if (!enCollision(nouvelle_r, x + essais[e], y)) {
                    decalage = essais[e];
                    ou = noms[e];
                    ok = true;
                    break;
                }
            }

            if (ok) {
                r = nouvelle_r;
                x = x + decalage;
                cout << "R " << ou << endl;
                if (decalage != 0) secours++;
            } else {
                cout << "R REFUSE" << endl;
            }
        }
        else if (a == "G") {
            if (!enCollision(r, x - 1, y)) {
                x = x - 1;
                cout << "G OK" << endl;
            } else {
                cout << "G REFUSE" << endl;
            }
        }
        else if (a == "D") {
            if (!enCollision(r, x + 1, y)) {
                x = x + 1;
                cout << "D OK" << endl;
            } else {
                cout << "D REFUSE" << endl;
            }
        }
        else if (a == "B") {
            if (!enCollision(r, x, y + 1)) {
                y = y + 1;
                cout << "B OK" << endl;
            } else {
                cout << "B REFUSE" << endl;
            }
        }
    }

    cout << "ROTATION " << r << " X " << x << " Y " << y << endl;
    cout << "SECOURS " << secours << endl;

    return 0;
}