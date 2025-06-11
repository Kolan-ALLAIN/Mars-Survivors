#ifndef CANNON_H
#define CANNON_H

#include <QWidget>
#include <vector>
#include "buildings/weapon.h"
#include "projectiles/bullet.h"

class Cannon: public Weapon {
    private:
        void shoot();

    public:
        Cannon(Game* game, int buildX, int buildY, Orientation orient);
        ~Cannon();
        void update(double dt) override;
        bool upgrade() override;
        const int OrigienAtkDmg = 5;
};

#endif // CANNON_H
