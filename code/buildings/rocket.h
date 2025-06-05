#ifndef ROCKET_H
#define ROCKET_H

#include "building.h" // Includes Obstacle.h, and Game.h indirectly

class Rocket: public Building {
    private:
        int upgradeEnergyCost;

    public:
        Rocket(Game* game, int buildX, int buildY, int width, int height);
        ~Rocket() override;
        int getUpgradeEnergyCost() const;
        void setUpgradeEnergyCost(int cost);
        void update(double dt) override;
        bool upgrade();
};

#endif // ROCKET_H
