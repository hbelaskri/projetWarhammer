
#include "Combat.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

#define BLACK   "\033[30m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"


// Lancer n dés et afficher chaque dé
// Un dé réussi = supérieur ou égal au seuil
void lancerDes(int nDes, int seuil, int& touches) {
    touches = 0;
    cout << YELLOW << "Resultats des des : ";
    for (int i = 0; i < nDes; i++) {
        int de = rand() % 6 + 1;
        cout << de << " ";
        if (de >= seuil) touches++; // si le dé >= seuil, c'est une touche
    }
    cout << endl;
}

// Astartes attaque Demon
void Combat::lancerCombat(Astartes& attaquant, Demon& defenseur) {
    if (attaquant.getPV() <= 0 || defenseur.getPV() <= 0) return; // pas de combat si PV <= 0
    int touches;
    lancerDes(attaquant.getAttaque(), attaquant.getAttaque(), touches);
    int degats = touches * attaquant.getDegats();
    defenseur.setPV(defenseur.getPV() - degats);
    cout << CYAN <<"Astartes attaque : " << degats << " PV infliges au Demon !"<< endl;
}

// Demon attaque Astartes
void Combat::lancerCombat(Demon& attaquant, Astartes& defenseur) {
    if (attaquant.getPV() <= 0 || defenseur.getPV() <= 0) return; // pas de combat si PV <= 0

    int touches;
    lancerDes(4, 3, touches); // 4 dés, touche si >= 3
    int degats = touches * attaquant.getDegats();
    defenseur.setPV(defenseur.getPV() - degats);
    cout <<MAGENTA<< "Demon attaque : " << degats << " PV infliges a l'Astartes !" << endl;
}



