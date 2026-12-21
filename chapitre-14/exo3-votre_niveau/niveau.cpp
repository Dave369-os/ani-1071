#include <iostream>
#include <vector>
#include <string>
using namespace std;

int main() {
    int S, H;
    cin>>S>>H;
    vector<string> niveau(H);
    for (int i = 0; i < H; i++) {
        cin>>niveau[i];
    }

    // Etape 1 : verifier les longueurs
    int W = niveau[0].size();
    bool malForme = false;
    for (int i = 0; i < H; i++) {
        if ((int)niveau[i].size() != W) {
            cout<<"LIGNE "<<(i + 1)<<" LONGUEUR "<<niveau[i].size()<<"\n";
            malForme = true;
        }
    }
    if (malForme) {
        cout<<"VERDICT MAL FORME"<<"\n";
        return 0;
    }

    // Etape 2 : taille et pieces
    cout<<"TAILLE "<<W<<" "<<H<<"\n";
    int pieces = 0;
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            if (niveau[i][j] == 'o') {
                pieces++;
            }
        }
    }
    cout<<"PIECES "<<pieces<<"\n";

    // Etape 3 : trous dans le sol
    // Sol = 2 dernieres lignes
    string avantDerniere = niveau[H - 2];
    string derniere = niveau[H - 1];

    int sautsPrecis = 0;
    bool aUnTrouOuvert = false;
    bool aUnTrouTropLarge = false;

    int j = 0;
    while (j < W) {
        if (avantDerniere[j] == '.') {
            int a = j;
            while (j < W && avantDerniere[j] == '.') {
                j++;
            }
            int b = j - 1;
            int largeur = b - a + 1;

            // Verifier si OUVERT : derniere ligne aussi '.' partout
            bool ouvert = true;
            for (int k = a; k <= b; k++) {
                if (derniere[k] != '.') {
                    ouvert = false;
                }
            }

            if (ouvert) {
                cout<<"TROU "<<a<< " " <<b<<" OUVERT"<<"\n";
                aUnTrouOuvert = true;
                if (largeur == S) {
                    sautsPrecis++;
                }
                if (largeur > S) {
                    aUnTrouTropLarge = true;
                }
            } else {
                cout<<"TROU "<<a<<" "<<b<<" BOUCHE"<<"\n";
            }
        } else {
            j++;
        }
    }

    // Etape 4 : verdict final
    cout<<"SAUTS PRECIS "<<sautsPrecis<<"\n";
    if (!aUnTrouOuvert) {
        cout<<"VERDICT SANS DANGER"<<"\n";
    } else if (aUnTrouTropLarge) {
        cout<<"VERDICT INFRANCHISSABLE"<<"\n";
    } else {
        cout<<"VERDICT FRANCHISSABLE"<< "\n";
    }
    return 0;
}