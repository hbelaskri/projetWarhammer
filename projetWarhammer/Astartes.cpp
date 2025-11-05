#include "Astartes.h"

Astartes::Astartes() {
    attaque = 4;
    degats = 3;
    defense = 3;
    pv = 15;
    armeActuelle = 0;

    // Ajouter armes de base
    ajouterArme(Arme("Plasma pistol (standard)", 4, 3, 3, "Range 8\", Piercing 1"));
    ajouterArme(Arme("Plasma pistol (supercharge)", 4, 3, 4, "Hot, Lethal 5+, Range 8\", Piercing 1"));
    ajouterArme(Arme("Power fist", 5, 3, 5, "Brutal"));
}

int Astartes::getAttaque() { return armes[armeActuelle].getAttaque(); }
int Astartes::getDegats() { return armes[armeActuelle].getDegats(); }
int Astartes::getDefense() { return defense; }
int Astartes::getPV() { return pv; }
void Astartes::setPV(int p) { pv = p; }

void Astartes::ajouterArme(Arme a) { armes.push_back(a); }
void Astartes::choisirArme(int index) {
    if (index >= 0 && index < armes.size()) armeActuelle = index;
}
Arme Astartes::getArmeActuelle() { return armes[armeActuelle]; }

//  nouvelles méthodes
int Astartes::getNbArmes() { return armes.size(); }
Arme Astartes::getArme(int index) { return armes[index]; }
