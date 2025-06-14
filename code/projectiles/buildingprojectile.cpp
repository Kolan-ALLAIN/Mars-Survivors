#include "buildingprojectile.h"

BuildingProjectile::BuildingProjectile(Game* game, int damage, double buildX, double buildY, double width, double height, Enemy* itsTarget)
: Projectile(game,damage, buildX, buildY, width, height )
{
    target=itsTarget;
}
