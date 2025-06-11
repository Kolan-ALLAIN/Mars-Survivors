#ifndef SPADEFLOOR_H
#define SPADEFLOOR_H

#include <QWidget>
#include <vector>
#include "buildings/weapon.h"
#include "database/database.h"

class SpadeFloor : public Weapon
{
private:
    Database *d;

public:
    SpadeFloor(Game* game, int buildX, int buildY, Orientation orient);
    ~SpadeFloor();
    void update(double dt) override;
    bool upgrade() override;
};

#endif // SPADEFLOOR_H
