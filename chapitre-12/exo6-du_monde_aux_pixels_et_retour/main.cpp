#include <iostream>
#include <vector>
#include <string>

int main() {
    long long largeurMonde, largeurEcran;
    std::cin>>largeurMonde>>largeurEcran;

    int n;
    std::cin>>n;

    int exacts = 0;
    long long ecartMax = 0;

    for (int i = 0; i < n; i++) {
        long long monde;
        std::cin>>monde;

        long long pixel = 0;
        long long retour = 0;

        if (largeurEcran == 0) {
            pixel = 0;
            retour = 0;
        } else {
            pixel = monde * largeurEcran / largeurMonde;
            retour = pixel * largeurMonde / largeurEcran;
        }

        long long ecart = monde - retour;
        if (ecart < 0) ecart = -ecart;
        if (ecart == 0) exacts++;
        if (ecart > ecartMax) ecartMax = ecart;

        std::cout<<pixel<<" "<<retour<<" "<<ecart<<"\n";
    }

    std::cout<<"EXACTS "<<exacts<<"\n";
    std::cout<<"ECART MAX "<<ecartMax<<"\n";
    return 0;
}