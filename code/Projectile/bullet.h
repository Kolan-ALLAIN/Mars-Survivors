#ifndef BULLET_H
#define BULLET_H

#include "buildingprojectile.h"

class Bullet : public BuildingProjectile
{
public:
    Bullet(Game* game, double buildX, double buildY, double width, double height, Enemy* itsTarget);
    ~Bullet();
    void update(double dt);
};

#endif // BULLET_H
