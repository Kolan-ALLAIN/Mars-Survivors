#ifndef ENEMYPROJECTILE_H
#define ENEMYPROJECTILE_H

#include "projectile.h"


class EnemyProjectile : public Projectile
{
public:
    EnemyProjectile(Game* game, double buildX, double buildY, double width, double height, Building* itsTarget);
    ~EnemyProjectile();
    Building * target;
    Game* getGame();
};

#endif // ENEMYPROJECTILE_H
