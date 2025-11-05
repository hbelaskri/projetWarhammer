#ifndef ARME_H
#define ARME_H
#include <string>
using namespace std;

class Arme {
private:
    string nom;
    int attaque;    // nombre de dés à lancer
    int seuil;      // dé >= seuil = touche
    int degats;     // PV infligés par touche
    string description;
public:
    Arme(string n, int atk, int s, int dmg, string desc)
        : nom(n), attaque(atk), seuil(s), degats(dmg), description(desc) {
    }

    string getNom() { return nom; }
    int getAttaque() { return attaque; }
    int getSeuil() { return seuil; }
    int getDegats() { return degats; }
    string getDescription() { return description; }
};

#endif
