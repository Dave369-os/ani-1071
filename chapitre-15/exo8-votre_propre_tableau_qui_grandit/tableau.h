#pragma once

class Tableau {
private:
    int* donnees;
    int nb;
    int cap;
    bool doublement;
    long long nbCopies;
    long long nbAgrandissements;

    void agrandir() {
        int nouvelleCap;
        if (doublement) {
            nouvelleCap = cap * 2;
        } else {
            nouvelleCap = cap + 10;
        }

        int* nouvelles = new int[nouvelleCap];
        for (int i = 0; i < nb; i++) {
            nouvelles[i] = donnees[i];
        }
        nbCopies += nb;
        nbAgrandissements++;

        delete[] donnees;
        donnees = nouvelles;
        cap = nouvelleCap;
    }

public:
    // doublement = true  : capacite x2 a chaque agrandissement
    // doublement = false : capacite +10 a chaque agrandissement
    Tableau(bool doublement_ = true) {
        doublement = doublement_;
        nb = 0;
        cap = doublement ? 1 : 10;
        donnees = new int[cap];
        nbCopies = 0;
        nbAgrandissements = 0;
    }

    // Regle des trois : constructeur de copie
    Tableau(const Tableau& autre) {
        doublement = autre.doublement;
        nb = autre.nb;
        cap = autre.cap;
        nbCopies = autre.nbCopies;
        nbAgrandissements = autre.nbAgrandissements;
        donnees = new int[cap];
        for (int i = 0; i < nb; i++) {
            donnees[i] = autre.donnees[i];
        }
    }

    // Regle des trois : operateur d'affectation
    Tableau& operator=(const Tableau& autre) {
        if (this == &autre) {
            return *this;
        }
        int* nouvelles = new int[autre.cap];
        for (int i = 0; i < autre.nb; i++) {
            nouvelles[i] = autre.donnees[i];
        }
        delete[] donnees;
        donnees = nouvelles;
        nb = autre.nb;
        cap = autre.cap;
        doublement = autre.doublement;
        nbCopies = autre.nbCopies;
        nbAgrandissements = autre.nbAgrandissements;
        return *this;
    }

    // Regle des trois : destructeur
    ~Tableau() {
        delete[] donnees;
    }

    void ajouter(int valeur) {
        if (nb == cap) {
            agrandir();
        }
        donnees[nb] = valeur;
        nb++;
    }

    int lire(int indice) const {
        return donnees[indice];
    }

    int taille() const {
        return nb;
    }

    int capacite() const {
        return cap;
    }

    void vider() {
        nb = 0;
    }

    long long copies() const {
        return nbCopies;
    }

    long long agrandissements() const {
        return nbAgrandissements;
    }
};