#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {
    int W, H;
    cin>>W>>H;

    vector<string> grille(H);
    for (int i = 0; i < H; i++) {
        cin>>grille[i];
    }

    vector<string> boite(4);
    for (int i = 0; i < 4; i++) {
        cin >> boite[i];
    }

    int r, x, y;
    cin>>r>>x>>y;

    // 1. Récupérer les X de la boîte : (cx, cy)
    vector<int> cxs;
    vector<int> cys;
    for (int cy = 0; cy < 4; cy++) {
        for (int cx = 0; cx < 4; cx++) {
            if (boite[cy][cx] == 'X') {
                cxs.push_back(cx);
                cys.push_back(cy);
            }
        }
    }

    // 2. Appliquer r quarts de tour : (cx, cy) -> (3 - cy, cx)
    r = r % 4;
    for (int k = 0; k < r; k++) {
        for (int i = 0; i < 4; i++) {
            int old_cx = cxs[i];
            int old_cy = cys[i];
            cxs[i] = 3 - old_cy;
            cys[i] = old_cx;
        }
    }

    // 3. Fonction collision en lambda : on teste une position y_pos
    auto enCollision = [&](int y_pos) -> bool {
        for (int i = 0; i < 4; i++) {
            int col = x + cxs[i];
            int row = y_pos + cys[i];

            // mur gauche / droit
            if (col < 0 || col >= W) return true;
            // sol
            if (row >= H) return true;
            // pile : seulement si dans la grille
            // au-dessus (row < 0) = pas de collision
            if (row >= 0 && grille[row][col] == '#') return true;
        }
        return false;
    };

    // 4. Collision initiale ?
    if (enCollision(y)) {
        cout << "COLLISION" << endl;
        return 0;
    }

    // 5. Calculer d : descendre tant que possible
    int d = 0;
    while (!enCollision(y + d + 1)) {
        d++;
    }

    // 6. Dessiner : copie de la grille
    vector<string> out = grille;

    // Fantôme d'abord (+)
    for (int i = 0; i < 4; i++) {
        int col = x + cxs[i];
        int row = y + d + cys[i];
        if (row >= 0 && row < H && col >= 0 && col < W) {
            if (out[row][col] == '.') {
                out[row][col] = '+';
            }
        }
    }

    // Pièce par-dessus (@) -> écrase le + si chevauchement
    for (int i = 0; i < 4; i++) {
        int col = x + cxs[i];
        int row = y + cys[i];
        if (row >= 0 && row < H && col >= 0 && col < W) {
            out[row][col] = '@';
        }
    }

    cout << "DESCENTE " << d << endl;
    for (int i = 0; i < H; i++) {
        cout << out[i] << endl;
    }

    return 0;
}