#ifndef ENEMYMISSILE_H
#define ENEMYMISSILE_H

#include "enemyprojectile.h"

class EnemyMissile : public EnemyProjectile
{
public:
    EnemyMissile(Game* game, double buildX, double buildY, int width, int height, Building* itsTarget, int damage);
    ~EnemyMissile();
    void update(double dt);
private:
    int level;
    int range;

};

#endif // ENEMYMISSILE_H
