#include "Interpreteur.h"
#include <iostream>
#include <stdexcept>

using namespace std;

Interpreteur::Interpreteur() {
    for (int i = 0; i < 26; i++) {
        variables[i] = 0;
        estDefinie[i] = false;
    }
}

void Interpreteur::nettoyerStr(string& chaine) {
    string tmp = "";
    for (int i = 0; i < chaine.length(); i++) {
        if (chaine[i] != ' ' && chaine[i] != '\t') {
            tmp += chaine[i];
        }
    }
    chaine = tmp;
}

void Interpreteur::traiterInstruction(string instruction) {
    if (instruction.empty()) return;

    size_t posEgal = instruction.find('=');
    if (posEgal == string::npos) {
        throw invalid_argument("Instruction invalide (manque =)");
    }

    string partieG = instruction.substr(0, posEgal);
    nettoyerStr(partieG);
    
    if (partieG.length() != 1 || partieG[0] < 'a' || partieG[0] > 'z') {
        throw invalid_argument("Nom de variable incorrect");
    }
    
    int indexVar = partieG[0] - 'a';
    string partieD = instruction.substr(posEgal + 1);

    try {
        arbreCalcul.construire(partieD);
        int res = arbreCalcul.evaluer(variables, estDefinie);
        
        variables[indexVar] = res;
        estDefinie[indexVar] = true;
        
        cout << "Instruction OK : " << partieG[0] << " = " << res << endl;

    } catch (const exception& e) {
        cerr << "Erreur : " << e.what() << endl;
    }
}
