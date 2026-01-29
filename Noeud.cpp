#include "Noeud.h"
#include <iostream> 

using namespace std;

Noeud::Noeud(int val) : type(VAL), texte(""), valeur(val), fg(NULL), fd(NULL) {}

Noeud::Noeud(string t, int typeNode) : type(typeNode), texte(t), valeur(0), fg(NULL), fd(NULL) {}

Noeud::~Noeud() {
    if (this->fg != NULL) {
        delete this->fg;
        this->fg = NULL;
    }
    if (this->fd != NULL) {
        delete this->fd;
        this->fd = NULL;
    }
}

int Noeud::getType() const { return this->type; }
int Noeud::getValeur() const { return this->valeur; }
string Noeud::getTexte() const { return this->texte; }
Noeud* Noeud::getFg() const { return this->fg; }
Noeud* Noeud::getFd() const { return this->fd; }

void Noeud::setFg(Noeud* n) {
    if (this->fg != NULL) delete this->fg;
    this->fg = n;
}

void Noeud::setFd(Noeud* n) {
    if (this->fd != NULL) delete this->fd;
    this->fd = n;
}