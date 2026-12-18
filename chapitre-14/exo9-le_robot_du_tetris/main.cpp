#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int W, H;
vector<string> G;

// Vrai si la piece (cases cx[i], cy[i] dans sa boite) posee en (x, y) touche
// un mur, le sol ou un '#'. Le plafond n'est pas solide.
bool coll(const int cx[], const int cy[], int x, int y) {
    for (int i = 0; i < 4; i++) {
        int c = x + cx[i], r = y + cy[i];
        if (c < 0 || c >= W || r >= H) return true;
        if (r >= 0 && G[r][c] == '#') return true;
    }
    return false;
}

int main() {
    if (!(cin >> W >> H)) return 0;
    G.assign(H, "");
    for (int i = 0; i < H; i++) cin >> G[i];
    int n;
    cin >> n;
    int tot = 0, score = 0;

    for (int k = 1; k <= n; k++) {
        vector<string> b(4);
        for (int i = 0; i < 4; i++) cin >> b[i];

        int bx[4], by[4], m = 0;
        for (int y = 0; y < 4; y++)
            for (int x = 0; x < 4; x++)
                if (b[y][x] == 'X' && m < 4) { bx[m] = x; by[m] = y; m++; }

        bool ok = false;
        int best = 1000000000, br = 0, bl = 0, bcol = 0;
        vector<string> bestG;

        for (int rot = 0; rot < 4; rot++) {
            int cx[4], cy[4];
            for (int i = 0; i < 4; i++) { cx[i] = bx[i]; cy[i] = by[i]; }
            for (int t = 0; t < rot; t++)
                for (int i = 0; i < 4; i++) {
                    int o = cx[i];
                    cx[i] = 3 - cy[i];
                    cy[i] = o;
                }

            for (int x = -3; x < W; x++) {
                int y = -4;
                if (coll(cx, cy, x, y)) continue;
                while (!coll(cx, cy, x, y + 1)) y++;

                bool haut = false;
                for (int i = 0; i < 4; i++)
                    if (y + cy[i] < 0) haut = true;
                if (haut) continue;

                // pose sur une copie
                vector<string> c = G;
                for (int i = 0; i < 4; i++) c[y + cy[i]][x + cx[i]] = '#';

                // effacement : on garde les lignes non pleines, de bas en haut
                vector<string> net;
                int lignes = 0;
                for (int r = H - 1; r >= 0; r--) {
                    bool pleine = true;
                    for (int col = 0; col < W; col++)
                        if (c[r][col] == '.') pleine = false;
                    if (pleine) lignes++;
                    else net.push_back(c[r]);
                }
                vector<string> ng(H, string(W, '.'));
                for (int i = 0; i < (int)net.size(); i++) ng[H - 1 - i] = net[i];

                // note = trous + hauteur, sur la grille apres effacement
                int trous = 0, hauteur = 0;
                for (int col = 0; col < W; col++) {
                    bool vu = false;
                    for (int r = 0; r < H; r++) {
                        if (ng[r][col] == '#') vu = true;
                        else if (vu) trous++;
                    }
                }
                for (int r = 0; r < H; r++)
                    if (ng[r].find('#') != string::npos) { hauteur = H - r; break; }

                int note = trous + hauteur;
                if (note < best) { // strict : l'egalite garde la premiere trouvee
                    best = note;
                    br = rot;
                    bl = lignes;
                    bestG = ng;
                    int mn = 3;
                    for (int i = 0; i < 4; i++) mn = min(mn, cx[i]);
                    bcol = x + mn;
                    ok = true;
                }
            }
        }

        if (!ok) {
            cout << "PIECE " << k << " PERDU\n";
            break;
        }
        cout << "PIECE " << k << " ROTATION " << br << " COLONNE " << bcol
             << " LIGNES " << bl << " NOTE " << best << "\n";
        G = bestG;
        tot += bl;
        if (bl == 1) score += 40;
        else if (bl == 2) score += 100;
        else if (bl == 3) score += 300;
        else if (bl == 4) score += 1200;
    }

    cout << "LIGNES " << tot << "\nSCORE " << score << "\n";
    return 0;
}