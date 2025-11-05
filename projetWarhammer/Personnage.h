#ifndef PERSONNAGE_H
#define PERSONNAGE_H

#include <string>
#include <iostream>
using namespace std;

class Personnage {
protected:
    string nom;
    int attaque;
    int degats;
    int defense;
    int pv;
public:
    Personnage(string n, int a, int d, int def, int p);

    virtual void afficherStats();
    string getNom();
    int getPV();
    int getAttaque();
    int getDegats();
    int getDefense();
    void recevoirDegats(int dmg);
};

#endif
