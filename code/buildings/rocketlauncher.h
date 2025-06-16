#ifndef ROCKETLAUNCHER_H
#define ROCKETLAUNCHER_H

#include "weapon.h"
#include "projectiles/missile.h"

class RocketLauncher: public Weapon {
    private:
        double atkRadius;
        void shoot();
        bool locateNearestEnemy();

    public:
        RocketLauncher(Game* game, int buildX, int buildY, Orientation orient);
        ~RocketLauncher();
        void update(double dt) override;
        bool upgrade() override;
};

#endif // ROCKETLAUNCHER_H
