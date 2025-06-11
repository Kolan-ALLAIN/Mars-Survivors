#ifndef MINIGUN_H
#define MINIGUN_H

#include "database/database.h"
#include "weapon.h"
#include "projectiles/bullet.h"

class Minigun : public Weapon
{
public:
    Minigun(Game* game, int buildX, int buildY, Orientation orient);
    ~Minigun();
    void update(double dt) override;
    bool upgrade() override;
private:
    void shoot();
    Database *d;
};

#endif // MINIGUN_H
