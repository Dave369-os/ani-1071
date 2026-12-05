#include <iostream>
#include <vector>
#include <string>

int main() {
    int n;
    std::cin >> n;

    int avancent = 0;
    int dessines = 0;
    int surlignes = 0;

    for (int i = 0; i < n; i++) {
        std::string nom;
        int visible, actif, selectionne;
        std::cin>>nom>>visible>>actif>>selectionne;

        std::string regles;
        std::string ecran;
        std::string surligne;

        if (actif == 1) {
            regles = "AVANCE";
            avancent++;
        } else {
            regles = "FIGE";
        }

        if (visible == 1) {
            ecran = "DESSINE";
            dessines++;
        } else {
            ecran = "IGNORE";
        }

        if (selectionne == 1 && visible == 1) {
            surligne = "SURLIGNE";
            surlignes++;
        } else {
            surligne = "-";
        }

        std::cout<<nom<<" "<<regles<<" "<<ecran<<" "<<surligne<<"\n";
    }

    std::cout<<"AVANCENT "<<avancent<<"\n";
    std::cout<<"DESSINES "<<dessines<<"\n";
    std::cout<<"SURLIGNES "<<surlignes<<"\n";
    return 0;
}