#ifndef ROCKET_H
#define ROCKET_H

#include "building.h"

class Rocket : public Building {
private:
    int itsUpgradeEnergyCost;
    int itsUpgradeMaterialsCost;

public:
    // Constructor
    Rocket(Game* game, int buildX, int buildY, int width, int height);

    // Destructor
    ~Rocket() override;

    // Getter for the Rocket-specific upgrade energy cost
    int getUpgradeEnergyCost() const;
    int getUpgradeMatterCost() const;

    // Setter for the Rocket-specific upgrade energy cost
    void setUpgradeEnergyCost(int cost);
    void setUpgradeMatterCost(int cost);

    void update(double dt) override;
    int upgrade();

};

#endif // ROCKET_H
