#ifndef WALL_H
#define WALL_H

#include "building.h"
#include "database/database.h"

class Wall: public Building {
    private:
        Database *d;

    public:
        Wall(Game* game, int buildX, int buildY);
        ~Wall();
        void update(double dt) override;
        bool upgrade() override;
};

#endif // WALL_H
