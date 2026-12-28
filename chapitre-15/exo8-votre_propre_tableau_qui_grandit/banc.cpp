#include <iostream>
#include "tableau.h"

using namespace std;

int main() {
    Tableau t1(true);
    for (int i = 0; i < 10000; i++) {
        t1.ajouter(i);
    }
    cout << "regle : double, insertions : 10000, agrandissements : "
         << t1.agrandissements() << ", copies : " << t1.copies() << endl;

    Tableau t2(false);
    for (int i = 0; i < 10000; i++) {
        t2.ajouter(i);
    }
    cout << "regle : pas de dix, insertions : 10000, agrandissements : "
         << t2.agrandissements() << ", copies : " << t2.copies() << endl;

    return 0;
}