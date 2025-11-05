#ifndef COMBAT_H
#define COMBAT_H
#include "Astartes.h"
#include "Demon.h"

class Combat {
public:
    static void lancerCombat(Astartes& attaquant, Demon& defenseur);
    static void lancerCombat(Demon& attaquant, Astartes& defenseur);
};

#endif
