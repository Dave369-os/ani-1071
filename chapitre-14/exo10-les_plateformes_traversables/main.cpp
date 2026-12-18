#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long I, G;
    int p;
    if (!(cin >> I >> G >> p)) return 0;

    vector<long long> plat(p);
    for (int i = 0; i < p; i++) cin >> plat[i];

    long long n = 0;
    cin >> n;

    // La suite de touches est collee : on lit n chiffres un par un
    // (marche aussi si elle est separee par des espaces).
    string touches;
    char ch;
    while ((long long)touches.size() < n && cin >> ch) touches += ch;

    long long h = 0, v = 0;
    bool pose = true;
    bool aPose = false;      // s'est-il deja pose sur une plateforme ?
    long long plusHaute = 0;

    for (long long k = 1; k <= n; k++) {
        bool touche = (k - 1 < (long long)touches.size()) && touches[k - 1] == '1';

        // 1. saut
        if (touche && pose) v = I;

        // 2. gravite
        v -= G;

        // 3. deplacement
        long long avant = h;
        h += v;

        bool atterri = false;

        // 4. en descendant : plateformes traversees (pieds au niveau ou au-dessus avant)
        if (v < 0) {
            bool trouve = false;
            long long meilleure = 0;
            for (int i = 0; i < p; i++) {
                long long q = plat[i];
                if (avant >= q && h <= q) {
                    if (!trouve || q > meilleure) {
                        meilleure = q;
                        trouve = true;
                    }
                }
            }
            if (trouve) {
                h = meilleure;
                v = 0;
                atterri = true;
                if (!aPose || meilleure > plusHaute) {
                    plusHaute = meilleure;
                    aPose = true;
                }
            }
        }

        // 5. sinon, le sol
        if (!atterri && h <= 0) {
            h = 0;
            v = 0;
            atterri = true;
        }

        // 6. sinon, en l'air
        pose = atterri;

        cout << k << ' ' << h << ' ' << (pose ? "POSE" : "AIR") << '\n';
    }

    if (aPose) cout << "PLUS HAUTE " << plusHaute << '\n';
    else cout << "PLUS HAUTE AUCUNE" << '\n';
    return 0;
}
