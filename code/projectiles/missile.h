#ifndef MISSILE_H
#define MISSILE_H

#include "buildingprojectile.h"

class Missile : public BuildingProjectile
{
public:
    Missile(Game* game, int damage, double buildX, double buildY, double width, double height, Enemy* itsTarget,int itsLevel);
    ~Missile();
    void update(double dt);
private:
    int level;
    int range;

};

#endif // MISSILE_H
