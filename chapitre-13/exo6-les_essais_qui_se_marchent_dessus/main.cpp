#include <iostream>
#include <string>

int main() {
    long long pauseExigee = 0;
    std::cin>>pauseExigee;

    int nbLancements = 0;
    std::cin>>nbLancements;

    long long dernierValable = 0;
    bool premier = true;

    int valables = 0;
    int okValables = 0;
    bool tousOk = true;

    for (int i = 1; i <= nbLancements; i++) {
        long long instant = 0;
        std::string resultat;
        std::cin>>instant>>resultat;

        bool estValable = false;

        if (premier) {
            estValable = true;
            premier = false;
        } else {
            if (instant - dernierValable >= pauseExigee) {
                estValable = true;
            } else {
                estValable = false;
            }
        }

        if (estValable) {
            std::cout<<i<<" "<<instant<<" VALABLE"<<'\n';
            valables++;
            dernierValable = instant;

            if (resultat == "OK") {
                okValables++;
            } else {
                tousOk = false;
            }
        } else {
            std::cout<<i<<" "<<instant<<" TROP TOT"<<'\n';
        }
    }

    std::cout<<"VALABLES "<<valables<<'\n';
    std::cout<<"OK VALABLES "<<okValables<<'\n';

    if (tousOk) {
        std::cout<<"VERDICT STABLE"<<'\n';
    } else {
        std::cout<<"VERDICT INSTABLE"<<'\n';
    }

    return 0;
}