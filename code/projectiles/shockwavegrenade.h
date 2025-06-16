#ifndef SHOCKWAVEGRENADE_H
#define SHOCKWAVEGRENADE_H

#include "buildingprojectile.h"
#include "effects/shockwave.h"

class ShockwaveGrenade : public BuildingProjectile
{
public:
    ShockwaveGrenade(Game* game, int damage, double buildX, double buildY, double width, double height, Enemy* itsTarget,int itsLevel);
    ~ShockwaveGrenade();
    void update(double dt);
private:
    int level;
    int range;
    double force;
};

#endif // SHOCKWAVEGRENADE_H
