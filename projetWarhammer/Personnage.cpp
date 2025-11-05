#include "Personnage.h"

Personnage::Personnage(string n, int a, int d, int def, int p)
    : nom(n), attaque(a), degats(d), defense(def), pv(p) {
}

void Personnage::afficherStats() {
    cout << nom << " - Attaque: " << attaque
        << ", Degats: " << degats
        << ", Defense: " << defense
        << ", PV: " << pv << endl;
}

string Personnage::getNom() { return nom; }
int Personnage::getPV() { return pv; }
int Personnage::getAttaque() { return attaque; }
int Personnage::getDegats() { return degats; }
int Personnage::getDefense() { return defense; }

void Personnage::recevoirDegats(int dmg) {
    pv -= dmg;
    if (pv < 0) pv = 0;
}
