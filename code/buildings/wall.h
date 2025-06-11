#ifndef WALL_H
#define WALL_H

#include "building.h"
#include "database/database.h"

class wall : public Building
{
private:
    Database *d;

public:
    wall(Game* game, int buildX, int buildY);
    ~wall();
    void update(double dt) override;
    bool upgrade() override;
};

#endif // WALL_H
