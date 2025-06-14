#ifndef GIGALASER_H
#define GIGALASER_H

#include "buildings/weapon.h"

class GigaLaser: public Weapon {
    private:
        bool fire = false;

    public:
        GigaLaser(Game* game, int buildX, int buildY, Orientation orient);
        ~GigaLaser();
        bool isFiring();
        void setFire(bool state);
        void update(double dt) override;
        bool upgrade() override;
};

#endif // GIGALASER_H
