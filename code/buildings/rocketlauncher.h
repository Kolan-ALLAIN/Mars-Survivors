#ifndef ROCKETLAUNCHER_H
#define ROCKETLAUNCHER_H

#include "weapon.h"

class RocketLauncher : public Weapon
{
public:
    RocketLauncher(Game* game, int buildX, int buildY, Orientation orient);
    ~RocketLauncher();
    void update(double dt) override;
    bool upgrade() override;
private:
    void shoot();
};

#endif // ROCKETLAUNCHER_H
