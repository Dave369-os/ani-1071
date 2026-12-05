#include <iostream>
#include <vector>
#include <string>

struct Module {
    std::string nom;
    std::string camp;
    std::vector<std::string> inclusions;
};

std::vector<Module> mods;

int trouverIndex(std::string nom) {
    for (int i = 0; i < (int)mods.size(); i++) {
        if (mods[i].nom == nom) return i;
    }
    return -1;
}


int dfs(int u, std::vector<int> &visite) {
    visite[u] = 1;
    for (int i = 0; i < (int)mods[u].inclusions.size(); i++) {
        std::string nomInc = mods[u].inclusions[i];
        int v = trouverIndex(nomInc);
        if (v == -1) continue;

        if (mods[v].camp == "ECRAN" ||  mods[v].camp == "MOTEUR") {
            return v;
        }

        if (visite[v] == 0) {
            int res = dfs(v, visite);
            if (res != -1) return res;
        }
    }
    return -1;
}

int main() {
    int n;
    std::cin >> n;

    mods.resize(n);
    for (int i = 0; i < n; i++) {
        int k;
        std::cin >> mods[i].nom >> mods[i].camp >> k;
        mods[i].inclusions.resize(k);
        for (int j = 0; j < k; j++) {
            std::cin >> mods[i].inclusions[j];
        }
    }

    int violations = 0;

    for (int i = 0; i < n; i++) {
        if (mods[i].camp !=  "REGLES") 
            continue;

        std::vector<int> visite(n, 0);
        visite[i] = 1;

        int cible = -1;

        for (int j = 0; j < (int)mods[i].inclusions.size(); j++) {
            int v = trouverIndex(mods[i].inclusions[j]);
            if (v == -1) continue;
            if (mods[v].camp == "ECRAN" || mods[v].camp  == "MOTEUR") {
                cible = v;
                break;
            }
            if (visite[v] == 0) {
                int res = dfs(v, visite);
                if (res != -1) { cible = res; break; }
            }
        }

        if (cible != -1) {
            std::cout << "VIOLATION " << mods[i].nom << " vers " << mods[cible].nom << "\n";
            violations++;
        }
    }

    std::cout << "VIOLATIONS " << violations << "\n";
    if (violations == 0) 
         std::cout << "VERDICT TENUE\n";
    else 
        std::cout << "VERDICT ROMPUE\n";

    return 0;
}