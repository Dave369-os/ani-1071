#include <iostream>
#include <vector>
#include <string>

int main() {
    int n;
    std::cin>>n;

    struct Objet {
        std::string nom;
        std::string parent;
        long long xLocal;
        long long yLocal;
        long long echelleLocale;
        long long xMonde;
        long long yMonde;
        long long echelleMonde;
    };

    std::vector<Objet> objs(n);
    int racines = 0;

    for (int i = 0; i < n; i++) {
        std::cin>>objs[i].nom>>objs[i].parent>>objs[i].xLocal>>objs[i].yLocal>>objs[i].echelleLocale;

        int idxParent = -1;
        if (objs[i].parent !=  "-") {
            for (int k = 0; k < i; k++) {
                if (objs[k].nom == objs[i].parent) idxParent = k;
             }
         }

        if (idxParent == -1) {
            objs[i].xMonde = objs[i].xLocal;
            objs[i].yMonde = objs[i].yLocal;
            objs[i].echelleMonde = objs[i].echelleLocale;
            racines++;
        } else {
            long long ep = objs[idxParent].echelleMonde;
            objs[i].echelleMonde = ep * objs[i].echelleLocale / 1000;
            objs[i].xMonde = objs[idxParent].xMonde + ep * objs[i].xLocal / 1000;
            objs[i].yMonde = objs[idxParent].yMonde + ep * objs[i].yLocal / 1000;
         }
    }

    for (int i = 0; i < n; i++) {
        std::cout<<objs[i].nom<< " " <<objs[i].xMonde<< " " <<objs[i].yMonde<< " " <<objs[i].echelleMonde<<"\n";
    }
    std::cout<<"RACINES "<<racines <<"\n";
    return 0;
}