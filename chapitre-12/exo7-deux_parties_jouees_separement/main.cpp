#include <iostream>
#include <vector>
#include <string>

int main() {
    int n;
    std::cin >> n;

    std::vector<int> moveA(n);
    std::vector<int> moveB(n);
    for (int i = 0; i < n; i++) {
        std::cin>>moveA[i]>>moveB[i];
    }
    int bruit;
    std::cin>>bruit;

    long long posA = 0;
    long long posB = 0;
    int premiereDivergence = 0;
    int toursIdentiques = 0;

    for (int i = 0; i < n; i++) {
        int tour = i + 1;
        posA += moveA[i];
        posB += moveB[i] + bruit;

        if (posA == posB) {
            std::cout<<tour << " " << posA <<" " << posB << " ok\n";
            toursIdentiques++;
        } else {
            std::cout << tour<< " " << posA <<" " << posB <<" divergence\n";
            if (premiereDivergence == 0) premiereDivergence = tour;
        }
    }

    std::cout<<"PREMIERE DIVERGENCE "<<premiereDivergence<<"\n";
    std::cout << "TOURS IDENTIQUES "<<toursIdentiques<<"\n";
    if (premiereDivergence == 0) std::cout<<"VERDICT DETERMINISTE\n";
    else std::cout<<"VERDICT ROMPU\n";

    return 0;
}