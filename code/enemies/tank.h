#ifndef TANK_H
#define TANK_H

#include "enemy.h"

class Tank: public Enemy {
    private:
        double range;

    public:
        Tank(Game *game, int startX, int startY);
        void update(double dt) override;
        void onDeath() override;
};

#endif // TANK_H
