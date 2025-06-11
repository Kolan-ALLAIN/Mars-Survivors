#ifndef SHOCKWAVEGRENADELAUNCHER_H
#define SHOCKWAVEGRENADELAUNCHER_H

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
};

#endif // SHOCKWAVEGRENADELAUNCHER_H
