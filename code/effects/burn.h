#ifndef BURN_H
#define BURN_H

#include "effects/effect.h"

class Burn: public Effect {
    private:
        int dmg;
        double delay;
        double defaultDelay;
        bool inflictDmg = false;

    public:
        Burn(int level);
        Burn(int level, double time);
        ~Burn();
        int getDamage();
        void update(double dt);
};

#endif // BURN_H
