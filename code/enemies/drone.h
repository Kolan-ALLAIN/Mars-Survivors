#ifndef DRONE_H
#define DRONE_H

#include "enemies/enemy.h"
#include "buildings/building.h"

class Drone : public Enemy {
    private:
        bool deathHandled = false;

    public:
        Drone(Game *game, int startX, int startY);
        void update(double dt) override;
        void onDeath() override;
};

#endif // DRONE_H
