#ifndef BULLET_H
#define BULLET_H

#include "buildingprojectile.h"

class Bullet : public BuildingProjectile
{
public:
    Bullet(Game* game, int damage, double buildX, double buildY, double width, double height, Enemy* itsTarget,int itsLevel);
    ~Bullet();
    void update(double dt);
private:
    int level;
};

#endif // BULLET_H
