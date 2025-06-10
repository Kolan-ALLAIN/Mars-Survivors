#ifndef WALL_H
#define WALL_H

#include "building.h"

class wall : public Building
{
public:
    wall(Game* game, int buildX, int buildY);
    ~wall();
    void update(double dt) override;
    bool upgrade() override;
};

#endif // WALL_H
