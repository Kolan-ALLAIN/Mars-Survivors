#ifndef UFO_H
#define UFO_H

#include "enemy.h"

class Ufo : public Enemy {
    private:
        int atkRange;

    public:
        Ufo(Game *game, int startX, int startY);
        void update(double dt) override;
        void onDeath() override;
};

#endif // UFO_H
