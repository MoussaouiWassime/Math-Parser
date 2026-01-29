#ifndef __ARBRE_H__
#define __ARBRE_H__

#include "Noeud.h"
#include <iostream>
#include <string>

class Arbre {
    private:
        Noeud* racine;

        int evaluerRecursif(const Noeud*, const int*, const bool*) const;
        bool estChiffre(char) const;
        bool estLettre(char) const;
        bool estOperateur(char) const;
        int stringToInt(std::string) const;

    public:
        Arbre();
        ~Arbre();
        void construire(std::string);
        int evaluer(const int*, const bool*) const;
        void affiche(std::ostream&) const;
};

#endif