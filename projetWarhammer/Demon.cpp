#include "Demon.h"

Demon::Demon() {
    attaque = 3;
    degats = 5;
    defense = 4;
    PV = 12;
}

int Demon::getAttaque() { return attaque; }
int Demon::getDegats() { return degats; }
int Demon::getDefense() { return defense; }
int Demon::getPV() { return PV; }
void Demon::setPV(int pv) { PV = pv; }
