#ifndef ROCKET_H
#define ROCKET_H

#include "building.h"

class Rocket: public Building {
    private:
        int upgradeEnergyCost;

    public:
        Rocket(Game* game, int buildX, int buildY);
        ~Rocket() override;
        int getUpgradeEnergyCost() const;
        void setUpgradeEnergyCost(int cost);
        void update(double dt) override;
        bool upgrade() override;
        BuildingType getType() override { return ROCKET; }
};

#endif // ROCKET_H
