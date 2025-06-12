#ifndef BURN_H
#define BURN_H

#include "effects/effect.h"

class Burn: public Effect {
    private:
        int dmg;
        double delay;
        double defaultDelay;

    public:
        Burn(int level);
        int getDamage();
        void resetTimer();
};

#endif // BURN_H
