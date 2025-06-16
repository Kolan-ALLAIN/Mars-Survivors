#ifndef TESLA_H
#define TESLA_H

#include "weapon.h"
#include <random>

class Tesla: public Weapon {
    private:
        void shoot();

    public:
        Tesla(Game* game, int buildX, int buildY, Orientation orient);
        ~Tesla();
        void update(double dt) override;
        bool upgrade() override;
};

#endif // TESLA_H
