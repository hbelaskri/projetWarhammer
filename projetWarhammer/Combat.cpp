#include "Combat.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

// Lancer n dés et afficher chaque dé
// Un dé réussi = supérieur ou égal au seuil
void lancerDes(int nDes, int seuil, int& touches) {
    touches = 0;
    cout << "Résultats des dés : ";
    for (int i = 0; i < nDes; i++) {
        int de = rand() % 6 + 1;
        cout << de << " ";
        if (de >= seuil) touches++; // si le dé >= seuil, c'est une touche
    }
    cout << endl;
}

// Astartes attaque Demon
void Combat::lancerCombat(Astartes& attaquant, Demon& defenseur) {
    int touches;
    lancerDes(attaquant.getAttaque(), attaquant.getAttaque(), touches); // seuil = attaque
    int degats = touches * attaquant.getDegats(); // chaque touche inflige degats
    defenseur.setPV(defenseur.getPV() - degats);
    cout << "Astartes attaque : " << degats << " PV infligés au Demon !" << endl;
}

// Demon attaque Astartes
void Combat::lancerCombat(Demon& attaquant, Astartes& defenseur) {
    int touches;
    lancerDes(attaquant.getAttaque(), attaquant.getAttaque(), touches); // seuil = attaque
    int degats = touches * attaquant.getDegats(); // chaque touche inflige degats
    defenseur.setPV(defenseur.getPV() - degats);
    cout << "Demon attaque : " << degats << " PV infligés à l'Astartes !" << endl;
}
