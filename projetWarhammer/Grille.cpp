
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
        cout << i << (i < 10 ? "  " : " ");
        for (int j = 0; j < colonnes; j++) {
            string c = cases[i][j];
            if (c == "A") cout << "\033[36m" << c << "\033[0m ";       // A cyan
            else if (c == "D") cout << "\033[35m" << c << "\033[0m ";  // D magenta
            else if (c == "O") cout << "\033[34m" << c << "\033[0m ";  // obstacle bleu
            else cout << c << " ";
        }
        cout << endl;
    }
}

void Grille::placerPersonnage(int x, int y, string symbole) {
    cases[x][y] = symbole;
}

bool Grille::deplacerPersonnage(int x1, int y1, int x2, int y2) {
    if (cases[x2][y2] == ".") {
        cases[x1][y1] = ".";
        return true;
    }
    return false;
}

bool Grille::estAdjacent(int x1, int y1, int x2, int y2) {
    return ((abs(x1 - x2) == 1 && y1 == y2) || (abs(y1 - y2) == 1 && x1 == x2));
}

void Grille::placerObstacles(int nbObstacles) {
    srand(time(0));
    int minX = 1, maxX = lignes - 2;
    int minY = 1, maxY = colonnes - 2;
    int places = 0;

    while (places < nbObstacles) {
        int x = rand() % (maxX - minX + 1) + minX;
        int y = rand() % (maxY - minY + 1) + minY;
        if (cases[x][y] == ".") {
            cases[x][y] = "O";
            places++;
        }
    }
}

bool Grille::estObstacle(int x, int y) {
    return cases[x][y] == "O";
}

int Grille::getHauteur() { return lignes; }
int Grille::getLargeur() { return colonnes; }

string Grille::getCase(int x, int y) {
    return cases[x][y];
}
