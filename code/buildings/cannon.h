#ifndef CANNON_H
#define CANNON_H

#include <QWidget>

#include "weapon.h"
#include <vector>
#include "projectiles/bullet.h"


class Cannon: public Weapon {
    private:
        void shoot();
        bool isEnemyInDirection(double enemyCenterX, double enemyCenterY, double cannonCenterX, double cannonCenterY);

    protected:
        std::vector<Bullet*> itsBullet;
        BuildingType getType() override { return type; }


    public:
        explicit Cannon(Game* game,BuildingType type, int buildX, int buildY, int width, int height);
        ~Cannon();
        void update(double dt);
        bool upgrade();
};

#endif // CANNON_H
