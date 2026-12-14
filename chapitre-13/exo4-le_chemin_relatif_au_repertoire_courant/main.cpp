#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string repertoireCourant;
    string dossierExecutable;

    cin>>repertoireCourant;
    cin>>dossierExecutable;
    (void)dossierExecutable;

    int nbFichiersExistants = 0;
    cin>>nbFichiersExistants;

    vector<string> fichiersExistants;
    for (int i = 0; i < nbFichiersExistants; i++) {
        string chemin;
        cin>>chemin;
        fichiersExistants.push_back(chemin);
    }

    int nbRessources = 0;
    cin>>nbRessources;

    int trouves = 0;
    int absents = 0;

    for (int i = 0; i < nbRessources; i++) {
        string relatif;
        cin >> relatif;

        // Assemblage avec une seule barre oblique
        string complet;
        if (!repertoireCourant.empty() && repertoireCourant[repertoireCourant.size() - 1] == '/') {
            complet = repertoireCourant + relatif;
        } else {
            complet = repertoireCourant + "/" + relatif;
        }

        // Recherche dans la liste des fichiers qui existent
        bool existe = false;
        for (int j = 0; j < (int)fichiersExistants.size(); j++) {
            if (fichiersExistants[j] == complet) {
                existe = true;
                break;
            }
        }

        if (existe) {
            cout <<complet<<" TROUVE"<<'\n';
            trouves++;
        } else {
            cout<<complet<<" ABSENT"<<'\n';
            absents++;
        }
    }

    cout<<"TROUVES "<<trouves<<'\n';
    cout<<"ABSENTS "<<absents<<'\n';

    return 0;
}