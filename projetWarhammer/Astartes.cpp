#include "Astartes.h"

Astartes::Astartes() {
    attaque = 4;
    degats = 3;
    defense = 3;
    pv = 15;
    armeActuelle = 0;

    // Ajouter uniquement l'arme standard (Plasma pistol standard)
    ajouterArme(Arme("Plasma pistol (standard)", 4, 3, 3,""));
}

int Astartes::getAttaque() { return armes[armeActuelle].getAttaque(); }
int Astartes::getDegats() { return armes[armeActuelle].getDegats(); }
int Astartes::getDefense() { return defense; }
int Astartes::getPV() { return pv; }
void Astartes::setPV(int p) { pv = p; }

void Astartes::ajouterArme(Arme a) { armes.push_back(a); }
void Astartes::choisirArme(int index) {
    if (index >= 0 && index < (int)armes.size()) armeActuelle = index;
}
Arme Astartes::getArmeActuelle() { return armes[armeActuelle]; }

int Astartes::getNbArmes() { return (int)armes.size(); }
Arme Astartes::getArme(int index) { return armes[index]; }
