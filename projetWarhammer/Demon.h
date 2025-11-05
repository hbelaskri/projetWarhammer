#ifndef DEMON_H
#define DEMON_H

class Demon {
private:
    int attaque;
    int degats;
    int defense;
    int PV;
public:
    Demon();
    int getAttaque();
    int getDegats();
    int getDefense();
    int getPV();
    void setPV(int pv);
};

#endif
