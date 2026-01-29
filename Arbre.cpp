#include "Arbre.h"
#include "Pile.h"
#include <stdexcept>
#include <iostream>

using namespace std;

Arbre::Arbre() : racine(NULL) {}

Arbre::~Arbre() {
    if (this->racine != NULL) {
        delete this->racine;
        this->racine = NULL;
    }
}

bool Arbre::estChiffre(char c) const { return c >= '0' && c <= '9'; }
bool Arbre::estLettre(char c) const { return c >= 'a' && c <= 'z'; }
bool Arbre::estOperateur(char c) const { return c == '+' || c == '-' || c == '*' || c == '/' || c == '%'; }

int Arbre::stringToInt(string chaine) const {
    int res = 0;
    for (int i = 0; i < chaine.length(); i++) {
        res = res * 10 + (chaine[i] - '0');
    }
    return res;
}

void Arbre::construire(string expression) {
    if (this->racine != NULL) {
        delete this->racine;
        this->racine = NULL;
    }

    Pile pile; 

    int i = 0;
    while (i < (int)expression.length()) {
        char c = expression[i];

        if (c == ' ') { 
            i++;
        }
        else {
            if (estChiffre(c)) {
                string nbStr = "";
                while (i < (int)expression.length() && estChiffre(expression[i])) {
                    nbStr += expression[i];
                    i++;
                }
                pile.empile(new Noeud(stringToInt(nbStr)));
            }
            else if (estLettre(c)) {
                string varStr(1, c);
                pile.empile(new Noeud(varStr, Noeud::VAR));
                i++;
            }
            else if (estOperateur(c)) {
                string opStr(1, c);
                pile.empile(new Noeud(opStr, Noeud::OP));
                i++;
            }
            else if (c == ')') {
                if (pile.estVide()) throw invalid_argument("Erreur syntaxe : pile vide");
                Noeud* droit = pile.sommet(); 
                pile.depile();

                if (pile.estVide()) throw invalid_argument("Erreur syntaxe : operateur manquant");
                Noeud* op = pile.sommet();
                pile.depile();

                if (pile.estVide()) throw invalid_argument("Erreur syntaxe : operande gauche manquant");
                Noeud* gauche = pile.sommet();
                pile.depile();

                if (op->getType() != Noeud::OP) {
                    throw invalid_argument("Erreur : L'element central n'est pas un operateur");
                }

                op->setFg(gauche);
                op->setFd(droit);

                pile.empile(op);
                
                i++;
            }
            else {
                i++;
            }
        }
    }

    if (pile.estVide()) {
        return; 
    }
    
    this->racine = pile.sommet();
}

int Arbre::evaluer(const int* variables, const bool* estDefinie) const {
    if (this->racine == NULL) return 0;
    return evaluerRecursif(this->racine, variables, estDefinie);
}

int Arbre::evaluerRecursif(const Noeud* n, const int* variables, const bool* estDefinie) const {
    if (n == NULL) return 0;

    int type = n->getType();

    if (type == Noeud::VAL) {
        return n->getValeur();
    }
    
    if (type == Noeud::VAR) {
        string nom = n->getTexte();
        int idx = nom[0] - 'a';
        
        if (idx < 0 || idx > 25) throw invalid_argument("Variable invalide");
        if (!estDefinie[idx]) throw invalid_argument("Variable non definie");
        
        return variables[idx];
    }

    if (type == Noeud::OP) {
        int g = evaluerRecursif(n->getFg(), variables, estDefinie);
        int d = evaluerRecursif(n->getFd(), variables, estDefinie);
        string operateur = n->getTexte();

        if (operateur == "+") return g + d;
        if (operateur == "-") return g - d;
        if (operateur == "*") return g * d;
        if (operateur == "%") {
            if (d == 0) throw invalid_argument("Modulo par zero");
            return g % d;
        }
        if (operateur == "/") {
            if (d == 0) throw invalid_argument("Division par zero");
            return g / d;
        }
    }
    return 0;
}

void Arbre::affiche(ostream& o) const {}
