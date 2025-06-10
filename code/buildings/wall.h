#ifndef WALL_H
#define WALL_H

#include "building.h"

class wall : public Building
{
public:
    wall(Game* game, BuildingType type, int buildX, int buildY, int width, int height);
    ~wall();
    void update(double dt) override;
    bool upgrade() override;
};

#endif // WALL_H
