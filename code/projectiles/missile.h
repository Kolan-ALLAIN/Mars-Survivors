#ifndef MISSILE_H
#define MISSILE_H

#include "buildingprojectile.h"

class Missile : public BuildingProjectile
{
public:
    Missile(Game* game, double buildX, double buildY, double width, double height, Enemy* itsTarget,int itsLevel);
};

#endif // MISSILE_H
