#ifndef ROCKETLAUNCHER_H
#define ROCKETLAUNCHER_H

#include "database/database.h"
#include "weapon.h"
#include "projectiles/missile.h"

class RocketLauncher : public Weapon
{
public:
    RocketLauncher(Game* game, int buildX, int buildY, Orientation orient);
    ~RocketLauncher();
    void update(double dt) override;
    bool upgrade() override;
private:
    void shoot();
    bool locateNearestEnemy();
    Database *d;


};

#endif // ROCKETLAUNCHER_H
