#ifndef KAMIKAZE_H
#define KAMIKAZE_H

#include "enemy.h"

class Kamikaze: public Enemy {
    public:
        Kamikaze(Game* game, int startX, int startY);
        void update(double dt) override;
        void onDeath() override;

    private:
        int deathDmg;
        int deathRange;
};

#endif // KAMIKAZE_H
