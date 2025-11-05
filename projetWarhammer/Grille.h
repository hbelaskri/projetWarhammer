#ifndef GRILLE_H
#define GRILLE_H
#include <vector>
#include <string>
using namespace std;

class Grille {
private:
    int lignes;
    int colonnes;
    vector<vector<string>> cases;
public:
    Grille(int l, int c);
    void afficher();
    bool deplacerPersonnage(int x1, int y1, int x2, int y2);
    void placerPersonnage(int x, int y, string symbole);
    bool estAdjacent(int x1, int y1, int x2, int y2);

    // Nouvelle fonction
    void placerObstacles(int nbObstacles);
    bool estObstacle(int x, int y);
};

#endif
