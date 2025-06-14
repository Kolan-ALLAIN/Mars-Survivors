#ifndef FLAMETHROWER_H
#define FLAMETHROWER_H

#include <vector>
#include "buildings/weapon.h"
#include "database/database.h"
#include "effects/burn.h"

class Flamethrower: public Weapon {
    private:
        void shoot();
        bool fire = false;
        double atkRadius;

    public:
        Flamethrower(Game* game, int buildX, int buildY, Orientation orient);
        ~Flamethrower();
        void update(double dt) override;
        bool upgrade() override;
        bool isFiring();
        void setFire(bool state);
};

#endif // FLAMETHROWER_H
