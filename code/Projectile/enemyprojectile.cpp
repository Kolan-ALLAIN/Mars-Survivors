#include "enemyprojectile.h"

EnemyProjectile::EnemyProjectile(Game* game, double buildX, double buildY, double width, double height, Building* itsTarget)
: Projectile(game, buildX, buildY, width, height )
{
    target=itsTarget;
}

EnemyProjectile::~EnemyProjectile() {}
