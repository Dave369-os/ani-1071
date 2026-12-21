#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {
    int W, H;
    cin >> W >> H;

    vector<string> niveau(H);
    for (int i = 0; i < H; i++) {
        cin >> niveau[i];
    }

    // Trouver le joueur et compter les pieces
    int x = 0, y = 0;
    int pieces = 0;
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            if (niveau[i][j] == 'P') {
                x = j;
                y = i;
                niveau[i][j] = '.';
            }
            if (niveau[i][j] == 'o') {
                pieces++;
            }
        }
    }

    int gagnePas = -1;
    if (pieces == 0) {
        gagnePas = 0;
    }

    // ETAPE 1 : on lit TOUS les deplacements d'abord, sans rien afficher
    int n;
    cin >> n;
    vector<int> tousDx(n);
    vector<int> tousDy(n);
    for (int i = 0; i < n; i++) {
        cin >> tousDx[i] >> tousDy[i];
    }

    // ETAPE 2 : maintenant seulement, on simule et on affiche
    for (int pas = 1; pas <= n; pas++) {
        int dx = tousDx[pas - 1];
        int dy = tousDy[pas - 1];

        // Axe X
        int nx = x + dx;
        if (nx >= 0 && nx < W && niveau[y][nx] != '#') {
            x = nx;
            if (niveau[y][x] == 'o') {
                niveau[y][x] = '.';
                pieces--;
            }
        }

        // Axe Y
        int ny = y + dy;
        if (ny >= 0 && ny < H && niveau[ny][x] != '#') {
            y = ny;
            if (niveau[y][x] == 'o') {
                niveau[y][x] = '.';
                pieces--;
            }
        }

        cout << x << " " << y << " RESTE ";
        if (pieces == 0) {
            cout << "AUCUNE";
        } else {
            for (int i = 0; i < pieces; i++) {
                cout << "|";
            }
        }
        cout << endl;

        if (pieces == 0 && gagnePas == -1) {
            gagnePas = pas;
        }
    }

    if (gagnePas != -1) {
        cout << "GAGNE AU PAS " << gagnePas << endl;
    } else {
        cout << "PAS ENCORE GAGNE" << endl;
    }
    return 0;
}