#include <iostream>
#include <string>
#include "Interpreteur.h"

using namespace std;

int main() {
    Interpreteur interp;
    string saisie;

    cout << "Tapez 'exit' pour finir" << endl;

    while (true) {
        if (!getline(cin, saisie)) {
            break;
        }

        if (saisie == "exit") {
            break;
        }

        interp.traiterInstruction(saisie);
    }

    cout << endl;

    return 0;
}