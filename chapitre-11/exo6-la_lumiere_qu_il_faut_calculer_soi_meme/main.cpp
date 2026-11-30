#include <iostream>

int main(){
    long long base_r, base_g, base_b;
    std::cin>>base_r>>base_g>>base_b;

    long long lx, ly, lz;
    std::cin>>lx>>ly>>lz;

    int n;
    std::cin>>n;

    int eclairees = 0;
    int sombres = 0;

    for(int i = 0; i < n; i++){
        long long nx, ny, nz;
        std::cin>>nx>>ny>>nz;

        long long lumiere = (nx * lx + ny * ly + nz *lz) / 1000;

        if(lumiere < 0) lumiere = 0;

        long long r2 = base_r * lumiere / 1000;
        long long g2 = base_g * lumiere / 1000;
        long long b2 = base_b * lumiere / 1000;

        if(r2 < 0) r2 = 0;
        if(r2 > 255) r2 = 255;
        if(g2 < 0) g2 = 0;
        if(g2 > 255) g2 = 255;
        if(b2 < 0) b2 = 0;
        if(b2 > 255) b2 = 255;

        std::cout<<lumiere<<" "<<r2<<" "<<g2<<" "<<b2<<"\n";

        if(lumiere > 0) eclairees++;
        else sombres++;
    }

    std::cout<<"ECLAIREES "<<eclairees<<"\n";
    std::cout<<"SOMBRES "<<sombres<<"\n";

    return 0;
}