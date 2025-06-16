#ifndef MINIGUN_H
#define MINIGUN_H

#include "weapon.h"
#include "projectiles/bullet.h"

class Minigun: public Weapon {
    private:
        void shoot();

    public:
        Minigun(Game* game, int buildX, int buildY, Orientation orient);
        ~Minigun();
        void update(double dt) override;
        bool upgrade() override;
};

#endif // MINIGUN_H
