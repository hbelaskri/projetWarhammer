#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include "Grille.h"
#include "Astartes.h"
#include "Demon.h"
#include "Combat.h"
using namespace std;

// Déplacement automatique du Demon (horizontal/vertical max 3 cases)
void deplacerDemonVersAstartes(int& xD, int& yD, int xA, int yA, Grille& plateau) {
    int newX = xD;
    int newY = yD;

    if (xD < xA) {
        int tentative = min(xD + 3, xA);
        if (!plateau.estObstacle(tentative, yD)) newX = tentative;
    }
    else if (xD > xA) {
        int tentative = max(xD - 3, xA);
        if (!plateau.estObstacle(tentative, yD)) newX = tentative;
    }
    else {
        if (yD < yA) {
            int tentative = min(yD + 3, yA);
            if (!plateau.estObstacle(xD, tentative)) newY = tentative;
        }
        else if (yD > yA) {
            int tentative = max(yD - 3, yA);
            if (!plateau.estObstacle(xD, tentative)) newY = tentative;
        }
    }

    plateau.deplacerPersonnage(xD, yD, newX, newY);
    plateau.placerPersonnage(newX, newY, "D");
    xD = newX;
    yD = newY;
}

int main() {
    srand(time(0));

    cout << "=== Bienvenue dans Warhammer 40000 Mini ===\n\n";

    Grille plateau(10, 10);
    Astartes astartes1;
    Demon demon1;

    int xA = 0, yA = 0;
    int xD = 9, yD = 9;

    plateau.placerPersonnage(xA, yA, "A");
    plateau.placerPersonnage(xD, yD, "D");

    // Générer 10 obstacles aléatoires
    plateau.placerObstacles(10);

    while (astartes1.getPV() > 0 && demon1.getPV() > 0) {
        system("CLS");
        plateau.afficher();
        cout << "PV Astartes: " << astartes1.getPV()
            << " | PV Demon: " << demon1.getPV() << endl;

        // Déplacement Astartes
        int nx, ny;
        cout << "Déplacement Astartes (x y) - max 3 cases depuis (" << xA << "," << yA << "): ";
        cin >> nx >> ny;

        int distance = max(abs(nx - xA), abs(ny - yA));
        if (distance <= 3 && !plateau.estObstacle(nx, ny) && plateau.deplacerPersonnage(xA, yA, nx, ny)) {
            plateau.placerPersonnage(nx, ny, "A");
            xA = nx; yA = ny;

            // Afficher grille avant le combat
            system("CLS");
            plateau.afficher();
            cout << "PV Astartes: " << astartes1.getPV()
                << " | PV Demon: " << demon1.getPV() << endl;

            // Combat si adjacent
            if (plateau.estAdjacent(xA, yA, xD, yD)) {
                // Choix d'arme
                cout << "\nChoisissez votre arme :\n";
                for (int i = 0; i < astartes1.getNbArmes(); i++) {
                    Arme a = astartes1.getArme(i);
                    cout << i + 1 << " - " << a.getNom()
                        << " (" << a.getDescription() << ")\n";
                }
                int choix;
                cin >> choix;
                astartes1.choisirArme(choix - 1);

                cout << "\nCombat lancé !" << endl;
                Combat::lancerCombat(astartes1, demon1);
                if (demon1.getPV() > 0)
                    Combat::lancerCombat(demon1, astartes1);
                system("pause");
            }

        }
        else {
            cout << "Déplacement impossible ! Case occupée, trop loin ou obstacle." << endl;
            continue;
        }

        // Déplacement Demon automatique
        deplacerDemonVersAstartes(xD, yD, xA, yA, plateau);

        // Combat après déplacement Demon si adjacent
        if (plateau.estAdjacent(xA, yA, xD, yD)) {
            system("CLS");
            plateau.afficher();
            cout << "PV Astartes: " << astartes1.getPV()
                << " | PV Demon: " << demon1.getPV() << endl;
            cout << "\nCombat lancé !" << endl;
            Combat::lancerCombat(astartes1, demon1);
            if (demon1.getPV() > 0)
                Combat::lancerCombat(demon1, astartes1);
            system("pause");
        }
    }

    system("CLS");
    plateau.afficher();
    if (astartes1.getPV() <= 0) cout << "Demon gagne !" << endl;
    else cout << "Astartes gagne !" << endl;

    return 0;
}
