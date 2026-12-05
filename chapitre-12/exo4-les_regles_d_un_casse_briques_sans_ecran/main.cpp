#include <iostream>
#include <vector>

int main() {
    int largeur;
    int hauteurBriques;
    std::cin>>largeur>>hauteurBriques;

    int nbBriques;
    std::cin>>nbBriques;
    std::vector<int> briques(nbBriques);
    std::vector<int> cassee(nbBriques, 0);
    for (int i = 0; i < nbBriques; i++) {
        std::cin>>briques[i];
    }

    int x, y, vx, vy;
    std::cin>>x>>y>>vx>>vy;

    int nbTours;
    std::cin>>nbTours;

    int score = 0;
    int rebonds = 0;
    int restantes = nbBriques;

    for (int tour = 1; tour <= nbTours; tour++) {
        x += vx;
        y += vy;

        if (x < 0 || x > largeur) {
            vx = -vx;
            rebonds++;
        }

        if (y == hauteurBriques) {
            for (int i = 0; i < nbBriques; i++) {
                if (cassee[i] == 0 && briques[i] == x) {
                    cassee[i] = 1;
                    restantes--;
                    score += 10;
                    vy = -vy;
                    break;
                }
            }
        }

        std::cout<<tour<<" "<<x<<" "<<y<< " " <<score<<"\n";
    }

    std::cout<<"BRIQUES "<<restantes<<"\n";
    std::cout<<"REBONDS "<<rebonds<<"\n";
    std::cout<<"SCORE "<<score<<"\n";
    return 0;
}