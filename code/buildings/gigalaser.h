#ifndef GIGALASER_H
#define GIGALASER_H

#include "weapon.h"
#include "database/database.h"

class GigaLaser : public Weapon
{
private:
    bool fire = false;
    Database* d;
    double fireDefaultDelay;
    double fireDelay;

public:
    GigaLaser(Game* game, int buildX, int buildY, Orientation orient);
    ~GigaLaser();
    bool isfiring();
    void setFire(bool state);
    void update(double dt) override;
    bool upgrade() override;
};

#endif // GIGALASER_H
