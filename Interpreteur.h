#ifndef __INTERPRETEUR_H__
#define __INTERPRETEUR_H__

#include <string>
#include "Arbre.h"

class Interpreteur {
    private:
        int variables[26];
        bool estDefinie[26];
        Arbre arbreCalcul;

        void nettoyerStr(std::string&);

    public:
        Interpreteur();
        void traiterInstruction(std::string);
    };

#endif