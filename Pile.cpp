#include "Pile.h"

using namespace std;

Pile::Pile() : taille(0), pile(NULL) {
}

Pile::Pile(const Pile & p)
{
    this->taille = p.taille;
    
    if (this->taille == 0)
        this->pile = NULL;
    else
        this->pile = new Noeud*[this->taille];

    for (int i = 0; i < this->taille; i++)
        pile[i] = this->pile[i];
}

Pile::~Pile()
{
    if (this->pile != NULL)
    {
        delete [] this->pile;
        this->pile = NULL;
    }
}

Pile &Pile::operator=(const Pile & p)
{
    if (this->pile != NULL) delete [] this->pile;

    this->taille = p.taille;

    if (this->taille == 0)
        this->pile = NULL;
    else {
        this->pile = new Noeud*[this->taille];
        for (int i = 0; i < this->taille; ++i)
            this->pile[i] = p.pile[i];
    }

    return *this;
}

bool Pile::estVide() const
{
    return this->taille == 0;
}

void Pile::depile()
{
    if (!this->estVide())
    {
        this->taille--;
        Noeud** newPile = NULL;
        
        if (taille > 0) {
            newPile = new Noeud*[this->taille];
            for (int i = 0; i < this->taille; i++)
                newPile[i] = this->pile[i];
        }
        
        delete [] this->pile;
        this->pile = newPile;
    }
}

void Pile::empile(Noeud* elt)
{    
    this->taille++;
    Noeud** newPile = new Noeud*[this->taille];
    
    for (int i = 0; i < this->taille-1; i++)
        newPile[i] = pile[i];
    newPile[this->taille-1] = elt;
    
    if (this->pile != NULL) delete [] this->pile;
    this->pile = newPile;
}

Noeud* Pile::operator[](int i) const
{
    return this->pile[i];
}

Noeud* Pile::operator[](int i)
{
    return this->pile[i];
}

Noeud* Pile::sommet() const {
    if (taille == 0) return NULL;
    return this->pile[taille - 1];
}

ostream& Pile::affiche(ostream& o) const
{
    o << "[Pile de taille " << this->taille << "]";
    return o;
}

ostream& operator<<(ostream& ostream, const Pile& p)
{
    return p.affiche(ostream);
}