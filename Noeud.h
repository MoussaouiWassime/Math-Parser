#ifndef __NOEUD_H__
#define __NOEUD_H__

#include <iostream>
#include <string>

class Noeud {
    public:
        static const int OP = 0;
        static const int VAL = 1;
        static const int VAR = 2;

    private:
        int type;
        std::string texte; 
        int valeur;
        
        Noeud* fg;
        Noeud* fd;

    public:
        Noeud(int);
        Noeud(std::string, int);
        ~Noeud();

        int getType() const;
        int getValeur() const;
        std::string getTexte() const;
        Noeud* getFg() const;
        Noeud* getFd() const;

        void setFg(Noeud*);
        void setFd(Noeud*);
};

#endif