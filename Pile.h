#ifndef __PILE_H__
#define __PILE_H__

#include <iostream>
#include "Noeud.h"

class Pile
{
    private:
        Noeud** pile;
        int taille;
    
    public:
        Pile();
        
        Pile(const Pile&);
        ~Pile();
        Pile& operator=(const Pile&);

        bool estVide() const;

        void depile();
        void empile(Noeud*);

        Noeud* operator[](int) const;
        Noeud* operator[](int);
        
        Noeud* sommet() const;

        std::ostream& affiche(std::ostream&) const;
};

std::ostream& operator<<(std::ostream&, const Pile&);

#endif