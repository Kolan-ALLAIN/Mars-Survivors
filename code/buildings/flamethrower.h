#ifndef FLAMETHROWER_H
#define FLAMETHROWER_H

#include <vector>
#include "buildings/weapon.h"
#include "database/database.h"

class Flamethrower : public Weapon
{
public:
    Flamethrower(Game* game, int buildX, int buildY, Orientation orient);
    ~Flamethrower();
    void update(double dt) override;
    bool upgrade() override;
    const int OrigienAtkDmg = 5;
private:
    void shoot();
    Database* d;

};

#endif // FLAMETHROWER_H
