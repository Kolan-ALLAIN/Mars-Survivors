#ifndef ENEMYPROJECTILE_H
#define ENEMYPROJECTILE_H

#include "projectile.h"

class Building;

class EnemyProjectile: public Projectile {
    public:
        EnemyProjectile(Game* game, int damage, double buildX, double buildY, double width, double height, Building* itsTarget);
        virtual ~EnemyProjectile() {}
        Building *target;
        Game* getGame();
};

#endif // ENEMYPROJECTILE_H
