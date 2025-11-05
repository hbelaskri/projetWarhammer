#ifndef ASTARTES_H
#define ASTARTES_H
#include "Arme.h"
#include <vector>
#include <string>
using namespace std;

class Astartes {
private:
    int attaque; // valeur par défaut si aucune arme
    int degats;
    int defense;
    int pv;
    vector<Arme> armes;
    int armeActuelle; // index de l'arme choisie
public:
    Astartes();
    int getAttaque();
    int getDegats();
    int getDefense();
    int getPV();
    void setPV(int pv);

    // Gestion armes
    void ajouterArme(Arme a);
    void choisirArme(int index);
    Arme getArmeActuelle();

    //  nouvelles méthodes publiques pour accéder aux armes
    int getNbArmes();
    Arme getArme(int index);
};

#endif
