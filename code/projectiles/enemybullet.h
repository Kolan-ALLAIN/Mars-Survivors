#ifndef ENEMYBULLET_H
#define ENEMYBULLET_H

#include "projectiles/enemyprojectile.h"
#include "projectile.h"
#include "game.h"

class EnemyBullet : public EnemyProjectile
{
public:
    EnemyBullet(Game* game, double buildX, double buildY, double width, double height, Building* itsTarget, int damage);
    virtual ~EnemyBullet();

    virtual void update(double dt) override;

private:
    double speed;
    int dmg;
    int level;
};


#endif // ENEMYBULLET_H
