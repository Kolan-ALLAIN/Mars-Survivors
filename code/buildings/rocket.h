#ifndef ROCKET_H
#define ROCKET_H

#include "building.h"

class Rocket: public Building {
    private:
        int upgradeEnergyCost;

    public:
        Rocket(Game* game,BuildingType type, int buildX, int buildY, int width, int height);
        ~Rocket() override;
        int getUpgradeEnergyCost() const;
        void setUpgradeEnergyCost(int cost);
        void update(double dt) override;
        bool upgrade();
        BuildingType getType() override { return type; }

};

#endif // ROCKET_H
