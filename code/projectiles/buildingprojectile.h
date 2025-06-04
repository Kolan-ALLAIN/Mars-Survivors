#ifndef BUILDINGPROJECTILE_H
#define BUILDINGPROJECTILE_H

#include "projectile.h"

class BuildingProjectile : public Projectile
{
public:
    BuildingProjectile(Game* game, double buildX, double buildY, double width, double height, Enemy* itsTarget);
    ~BuildingProjectile();
    Enemy* target;
};

#endif // BUILDINGPROJECTILE_H
