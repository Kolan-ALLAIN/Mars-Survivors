#ifndef ROCKET_H
#define ROCKET_H

#include "building.h"
#include "database/database.h"

class Rocket: public Building {
    private:
        int upgradeEnergyCost;
        Database *d;


    public:
        Rocket(Game* game, int buildX, int buildY);
        ~Rocket() override;
        int getUpgradeEnergyCost() const;
        void setUpgradeEnergyCost(int cost);
        void update(double dt) override;
        bool upgrade() override;
};

#endif // ROCKET_H
