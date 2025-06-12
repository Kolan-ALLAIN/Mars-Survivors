#ifndef WALL_H
#define WALL_H

#include "building.h"

class Wall: public Building {
    public:
        Wall(Game* game, int buildX, int buildY);
        ~Wall();
        void update(double dt) override;
        bool upgrade() override;
};

#endif // WALL_H
