#include <iostream>
#include <vector>
#include <string>


int main() {
    int W, H;
    std::cin>>W>>H;

    std::vector<std::string> grille(H);
    for (int i = 0; i < H; i++) {
        std::cin>>grille[i];
    }


    std::vector<char> palette(256);
    for (int i = 0; i < 7; i++) {
        char forme;
        char symbole;
        std::cin>>forme>>symbole;
        palette[forme] = symbole;
    }

    int cases = 0;
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            char c = grille[i][j];
            if (c == '.') {
                std::cout<<'.';
            } else {
                std::cout<<palette[c];
                cases++;
            }
        }
        std::cout<<"\n";
    }

    std::cout<<"CASES "<<cases<<"\n";
    return 0;
}