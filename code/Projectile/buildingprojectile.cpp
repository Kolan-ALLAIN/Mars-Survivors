#include "buildingprojectile.h"

BuildingProjectile::BuildingProjectile(Game* game, double buildX, double buildY, double width, double height, Enemy* itsTarget)
: Projectile(game, buildX, buildY, width, height )
{
    target=itsTarget;
}

BuildingProjectile::~BuildingProjectile() {}
