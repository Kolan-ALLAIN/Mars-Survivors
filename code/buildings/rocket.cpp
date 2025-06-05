#include "rocket.h"
#include "game.h"

const int MAX_ROCKET_LEVEL = 4;

Rocket::Rocket(Game* game, int buildX, int buildY, int width, int height)
    : Building(game, buildX, buildY, width, height),
    itsUpgradeEnergyCost(75)
{
    hp = 50;
    maxHp = 50;
    broken = false;
    disabled = false;
    energyConsumption = 20;   // Energy upkeep for the rocket (if any)
    buildingCost = 0;      // Cost to build the rocket
    upgradeCost = 500;        // Cost for the next general upgrade (from Building's upgrade mechanism)
    level = 1;
    repairCost = 100;         // Cost to repair the rocket

}

Rocket::~Rocket() {
    // Perform any cleanup specific to Rocket if necessary
}

int Rocket::getUpgradeEnergyCost() const {
    return itsUpgradeEnergyCost;
}

void Rocket::setUpgradeEnergyCost(int cost) {
    itsUpgradeEnergyCost = cost;
}

void Rocket::update(double dt) {
    // Prevent updates if the rocket is disabled or broken
    if (isDisabled() || isBroken()) {
        return;
    }

    // Implement Rocket-specific update logic here.
    // This could involve:
    // - Countdown to launch
    // - Checking conditions for launch
    // - Consuming specific resources over time if it's an active process
    // - Animation updates, etc.
    // 'dt' is the delta time since the last update, useful for time-based operations.

    // Example placeholder:
    // if (isReadyToLaunch()) {
    //     launch();
    // }
}

void Rocket::upgrade() {
    // This 'upgrade' method handles the general leveling up of the rocket.
    // It likely uses the 'upgradeCost' attribute inherited from the Building class.
    // The 'itsUpgradeEnergyCost' could be for a different, rocket-specific action or an additional cost.
/*
    if (level < MAX_ROCKET_LEVEL) {
        if (getGame()->getCurrentMatter() >= getUpgradeMatterCost() && getGame()->getAvailableEnergy() >= getUpgradeEnergyCost()) {
            getGame()->consumeMatter( getUpgradeMatterCost() );
            level++;
            maxHp += 50; // Increase max HP (example value)
            hp = maxHp;  // Optionally fully repair on upgrade
            // Return remaining matter
        }
    }
bool Rocket::upgrade() {
    // Example implementation for leveling up:
    // (Assuming MAX_ROCKET_LEVEL is defined, e.g., as a global const or static member)
    if (level < MAX_ROCKET_LEVEL
        && gameRef->consumeMatter(upgradeCost)
        && gameRef->getAvailableEnergy() >= getUpgradeEnergyCost())
    {
        energyConsumption += upgradeEnergyCost;
        level++;
        maxHp += 50;
        hp = maxHp;
    }
    return false;
}

// Not enough matter or max level reached, return original amount
*/
}
