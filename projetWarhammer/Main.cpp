#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <thread>
#include <chrono>
#include "Grille.h"
#include "Astartes.h"
#include "Demon.h"
#include "Combat.h"
using namespace std;

#define BLACK   "\033[30m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"

// Vérifie que le chemin est libre entre (x1,y1) et (x2,y2)
bool cheminLibre(int x1, int y1, int x2, int y2, Grille& plateau) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2 ? 1 : -1);
    int sy = (y1 < y2 ? 1 : -1);
    int err = dx - dy;
    int x = x1;
    int y = y1;
    while (true) {
        if (!(x == x1 && y == y1) && plateau.estObstacle(x, y))
            return false;
        if (x == x2 && y == y2) break;
        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x += sx; }
        if (e2 < dx) { err += dx; y += sy; }
    }
    return true;
}

// Déplacement automatique du démon (1 à 3 cases vers Astartes)
void deplacerDemonVersAstartes(int& xD, int& yD, int xA, int yA, Grille& plateau) {
    int distanceMax = 3;
    vector<pair<int, int>> deplacementsPossibles;

    for (int dx = -distanceMax; dx <= distanceMax; dx++) {
        for (int dy = -distanceMax; dy <= distanceMax; dy++) {
            if (abs(dx) > distanceMax || abs(dy) > distanceMax) continue;
            int nx = xD + dx;
            int ny = yD + dy;
            if (nx < 0 || nx >= plateau.getHauteur() || ny < 0 || ny >= plateau.getLargeur()) continue;
            if (cheminLibre(xD, yD, nx, ny, plateau) && plateau.deplacerPersonnage(xD, yD, nx, ny)) {
                deplacementsPossibles.push_back({ nx, ny });
            }
        }
    }

    if (!deplacementsPossibles.empty()) {
        pair<int, int> meilleur = deplacementsPossibles[0];
        int distMin = abs(meilleur.first - xA) + abs(meilleur.second - yA);
        for (auto& p : deplacementsPossibles) {
            int dist = abs(p.first - xA) + abs(p.second - yA);
            if (dist < distMin) {
                distMin = dist;
                meilleur = p;
            }
        }
        xD = meilleur.first;
        yD = meilleur.second;
        plateau.placerPersonnage(xD, yD, "D");
    }
}

// Petite animation de combat
void animationCombat(const string& texte) {
    vector<string> frames = {
        texte + "   ",
        texte + " ..",
        texte + " ...",
        texte + "    "
    };
    for (int i = 0; i < 4; i++) {
        cout << "\r\033[33m" << frames[i] << "\033[0m" << flush;
        this_thread::sleep_for(chrono::milliseconds(300));
    }
    cout << endl;
}

// Animation simple sur le plateau pendant le combat
void animationPlateau(Grille& plateau, int xA, int yA, int xD, int yD) {
    for (int i = 0; i < 4; i++) {
        plateau.placerPersonnage(xA, yA, "*");
        plateau.placerPersonnage(xD, yD, "*");
        system("CLS");
        plateau.afficher();
        this_thread::sleep_for(chrono::milliseconds(150));
        plateau.placerPersonnage(xA, yA, "A");
        plateau.placerPersonnage(xD, yD, "D");
        system("CLS");
        plateau.afficher();
        this_thread::sleep_for(chrono::milliseconds(150));
    }
}

int main() {
    srand((unsigned)time(0));
    cout << "===========================================" << endl;
    cout << "\033[36m=== Bienvenue dans Warhammer 40000 Mini ===\033[0m\n";
    cout << "===========================================" << endl;
    this_thread::sleep_for(chrono::milliseconds(900));

    Grille plateau(10, 10);
    Astartes astartes1;
    Demon demon1;

    int xA = 0, yA = 0;
    int xD = 9, yD = 9;
    bool megaArmeUtilisee = false;

    plateau.placerPersonnage(xA, yA, "A");
    plateau.placerPersonnage(xD, yD, "D");
    plateau.placerObstacles(10);

    while (astartes1.getPV() > 0 && demon1.getPV() > 0) {
        system("CLS");
        plateau.afficher();
        cout << "PV \033[36mAstartes: " << astartes1.getPV() << "\033[0m"
            << " | \033[35mPV Demon: " << demon1.getPV() << "\033[0m" << endl;

        int ligneDest, colonneDest;
        cout << "Deplacement Astartes (ligne colonne) - max 3 cases depuis (" << xA << "," << yA << "): ";
        cin >> ligneDest >> colonneDest;

        if (ligneDest < 0 || colonneDest < 0 || ligneDest >= plateau.getHauteur() || colonneDest >= plateau.getLargeur()) {
            cout << "Coordonnees invalides !" << endl;
            system("pause");
            continue;
        }

        int distance = max(abs(ligneDest - xA), abs(colonneDest - yA));
        if (distance > 3) {
            cout << "Deplacement trop loin !" << endl;
            system("pause");
            continue;
        }

        if (!cheminLibre(xA, yA, ligneDest, colonneDest, plateau)) {
            cout << "Chemin bloque par un obstacle !" << endl;
            system("pause");
            continue;
        }

        if (plateau.deplacerPersonnage(xA, yA, ligneDest, colonneDest)) {
            plateau.placerPersonnage(ligneDest, colonneDest, "A");
            xA = ligneDest; yA = colonneDest;
        }
        else {
            cout << "Deplacement impossible !" << endl;
            system("pause");
            continue;
        }

        if (astartes1.getPV() > 0 && demon1.getPV() > 0) {
            deplacerDemonVersAstartes(xD, yD, xA, yA, plateau);
        }

        system("CLS");
        plateau.afficher();
        cout << "PV \033[36mAstartes: " << astartes1.getPV() << "\033[0m"
            << " | \033[35mPV Demon: " << demon1.getPV() << "\033[0m" << endl;

        if (astartes1.getPV() > 0 && demon1.getPV() > 0 && plateau.estAdjacent(xA, yA, xD, yD)) {
            bool combatLance = false;
            while (!combatLance) {
                cout << CYAN << "Combat lance !\033[0m\n";
                cout << YELLOW << "Choisissez votre arme :\n";
                cout << "\0331 - Plasma pistol (standard) (Range 8\", Piercing 1)\n";
                cout << "\0332 - Mega arme (usage unique, inflige moitie PV du demon)\033[0m\n";

                int choix;
                cin >> choix;

                if (choix == 1) {
                    astartes1.choisirArme(0);
                    animationCombat("Astartes attaque !");
                    animationPlateau(plateau, xA, yA, xD, yD); // Animation plateau
                    Combat::lancerCombat(astartes1, demon1); // Déjà génère des dés aléatoires
                    combatLance = true;
                }
                else if (choix == 2) {
                    if (!megaArmeUtilisee) {
                        char rep;
                        cout << "Voulez-vous utiliser la mega arme ? (o/n) ";
                        cin >> rep;
                        if (rep == 'o' || rep == 'O') {
                            int degatsMega = demon1.getPV() / 2;
                            demon1.setPV(demon1.getPV() - degatsMega);
                            cout << "\033[33m>>> Mega arme utilisee ! -" << degatsMega << " PV au Demon !\033[0m\n";
                            megaArmeUtilisee = true;
                            combatLance = true;
                        }
                        else {
                            cout << "Choix annule, selectionnez une autre arme.\n";
                        }
                    }
                    else {
                        cout << "Mega arme deja utilisee. Selectionnez une autre arme.\n";
                    }
                }
                else {
                    cout << "Choix invalide, reessayez.\n";
                }
            }

            // Attaque du démon avec animation plateau
            if (demon1.getPV() > 0 && astartes1.getPV() > 0) {
                animationCombat("Demon attaque !");
                animationPlateau(plateau, xA, yA, xD, yD); // Animation plateau
                Combat::lancerCombat(demon1, astartes1); // Dés aléatoires corrects
            }

            system("pause");
        }
    }

    system("CLS");
    plateau.afficher();
    if (astartes1.getPV() <= 0) cout << "\033[35mDemon gagne !\033[0m" << endl;
    else cout << "\033[36mAstartes gagne !\033[0m" << endl;

    return 0;
}


