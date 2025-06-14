#include "enemyprojectile.h"

EnemyProjectile::EnemyProjectile(Game* game, int damage, double buildX, double buildY, double width, double height, Building* itsTarget)
: Projectile(game,damage, buildX, buildY, width, height )
{
    target=itsTarget;
}
