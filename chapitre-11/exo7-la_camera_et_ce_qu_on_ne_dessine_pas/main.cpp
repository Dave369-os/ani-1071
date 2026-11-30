#include <iostream>

int main(){
    long long vx, vy, vw, vh;
    std::cin>>vx>>vy>>vw>>vh;

    long long cx, cy, vueW, vueH;
    std::cin>>cx>>cy>>vueW>>vueH;

    int n;
    std::cin>>n;

    int visibles = 0;
    int ecartes = 0;

    long long gauche = cx - vueW / 2;
    long long droite = cx + vueW / 2;
    long long haut   = cy - vueH / 2;
    long long bas    = cy + vueH / 2;

    for(int i = 0; i < n; i++){
        long long mx, my;
        std::cin>>mx>>my;

        if(vueH == 0 || vueW == 0 || mx < gauche || mx > droite || my < haut || my > bas){
            std::cout<<"HORS VUE\n";
            ecartes++;
            continue;
        }

        long long ecranX = vx + (mx - gauche) * vw / vueW;
        long long ecranY = vy + (my - haut) * vh / vueH;

        std::cout<<ecranX<<" "<<ecranY<<"\n";
        visibles++;
    }

    std::cout<<"VISIBLES "<<visibles<<"\n";
    std::cout<<"ECARTES "<<ecartes<<"\n";

    return 0;
}