#ifndef BUILDINGPROJECTILE_H
#define BUILDINGPROJECTILE_H

#include "projectile.h"

class Enemy;

class BuildingProjectile: public Projectile {
    public:
        BuildingProjectile(Game* game, int damage, double buildX, double buildY, double width, double height, Enemy* itsTarget);
        virtual ~BuildingProjectile() {}
        Enemy* target;
};

#endif // BUILDINGPROJECTILE_H
