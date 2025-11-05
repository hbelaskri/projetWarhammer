#include "Grille.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

Grille::Grille(int l, int c) : lignes(l), colonnes(c) {
    cases.resize(l, vector<string>(c, "."));
}

void Grille::afficher() {
    cout << "   ";
    for (int j = 0; j < colonnes; j++) cout << j << " ";
    cout << endl;
    for (int i = 0; i < lignes; i++) {
        cout << i << " ";
        if (i < 10) cout << " ";
        for (int j = 0; j < colonnes; j++) {
            cout << cases[i][j] << " ";
        }
        cout << endl;
    }
}

void Grille::placerPersonnage(int x, int y, string symbole) {
    cases[x][y] = symbole;
}

bool Grille::deplacerPersonnage(int x1, int y1, int x2, int y2) {
    if (cases[x2][y2] == "." || cases[x2][y2] == "O") { // "." ou obstacle
        cases[x1][y1] = ".";
        return true;
    }
    return false;
}

bool Grille::estAdjacent(int x1, int y1, int x2, int y2) {
    return ((abs(x1 - x2) == 1 && y1 == y2) || (abs(y1 - y2) == 1 && x1 == x2));
}

// ---- Obstacles ----
void Grille::placerObstacles(int nbObstacles) {
    srand(time(0));
    int minX = 1, maxX = lignes - 2; // éviter les extrémités
    int minY = 1, maxY = colonnes - 2;
    int placés = 0;

    while (placés < nbObstacles) {
        int x = rand() % (maxX - minX + 1) + minX;
        int y = rand() % (maxY - minY + 1) + minY;
        if (cases[x][y] == ".") {
            cases[x][y] = "O"; // O = obstacle
            placés++;
        }
    }
}

bool Grille::estObstacle(int x, int y) {
    return cases[x][y] == "O";
}
