#ifndef SHOCKWAVEGRENADELAUNCHER_H
#define SHOCKWAVEGRENADELAUNCHER_H

#include "database/database.h"
#include "weapon.h"
#include "projectiles/shockwavegrenade.h"

class ShockwaveGrenadeLauncher : public Weapon
{
public:
    ShockwaveGrenadeLauncher(Game* game, int buildX, int buildY, Orientation orient);
    ~ShockwaveGrenadeLauncher();
    void update(double dt) override;
    bool upgrade() override;
private:
    void shoot();
    bool locateNearestEnemy();
    Database *d;

};

#endif // SHOCKWAVEGRENADELAUNCHER_H
