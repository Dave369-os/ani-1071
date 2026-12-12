#include <iostream>
#include <string>
#include <vector>

int main() {
    int nb_var;

    std::cin >> nb_var;
    std::vector<std::string> noms_var(nb_var);
    for (int i = 0; i < nb_var; ++i) std::cin >> noms_var[i];

    
    std::vector<std::string> ref_val(nb_var);
    for (int i = 0; i < nb_var; ++i) std::cin >> ref_val[i];

    int nb_essais;
    std::cin >> nb_essais;

    std::vector<std::string> noms_essai(nb_essais);
    std::vector<std::vector<std::string>> vals_essai(nb_essais, std::vector<std::string>(nb_var));
    std::vector<std::string> res_essai(nb_essais);
    std::vector<int> diffs(nb_essais, 0);

    for (int e = 0; e < nb_essais; ++e) {
        std::cin >> noms_essai[e];
        for (int i = 0; i < nb_var; ++i) std::cin >> vals_essai[e][i];
        std::cin >> res_essai[e];
        int d = 0;
        for (int i = 0; i < nb_var; ++i) {
            if (vals_essai[e][i] != ref_val[i]) d++;
        }
        diffs[e] = d;
    }

    // Y a-t-il une REFERENCE parmi les essais ?
    bool a_reference = false;
    std::string resultat_ref;
    for (int e = 0; e < nb_essais; ++e) {
        if (diffs[e] == 0) {
            a_reference = true;
            resultat_ref = res_essai[e];
            break;
        }
    }

    int concluants = 0;
    std::string cause = "aucune";
    bool cause_trouvee = false;

    for (int e = 0; e < nb_essais; ++e) {
        int d = diffs[e];
        std::string statut;
        if (d == 0) statut = "REFERENCE";
        else if (d == 1) statut = "CONCLUANT";
        else statut = "INUTILISABLE";

        std::cout << noms_essai[e] << ' ' << d << ' ' << statut << '\n';

        // Le bilan ne compte que si on a une référence pour comparer
        if (a_reference && d == 1) {
            concluants++;
            if (!cause_trouvee && res_essai[e] != resultat_ref) {
                for (int i = 0; i < nb_var; ++i) {
                    if (vals_essai[e][i] != ref_val[i]) {
                        cause = noms_var[i];
                        break;
                    }
                }
                cause_trouvee = true;
            }
        }
    }

    std::cout << "CONCLUANTS " << concluants << '\n';
    std::cout << "CAUSE " << cause << '\n';
    return 0;
}