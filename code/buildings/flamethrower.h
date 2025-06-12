#ifndef FLAMETHROWER_H
#define FLAMETHROWER_H

#include <vector>
#include "buildings/weapon.h"
#include "database/database.h"
#include "effects/burn.h"

class Flamethrower : public Weapon
{
public:
    Flamethrower(Game* game, int buildX, int buildY, Orientation orient);
    ~Flamethrower();
    void update(double dt) override;
    bool upgrade() override;
    const int OrigienAtkDmg = 5;
    bool isfiring();
    void setFire(bool state);
private:
    void shoot();
    bool fire = false;
    Database* d;

};

#endif // FLAMETHROWER_H
