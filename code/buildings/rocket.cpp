#include "rocket.h"
#include "game.h"

const int MAX_ROCKET_LEVEL = 4;

Rocket::Rocket(Game* game, int buildX, int buildY, int width, int height)
    : Building(game, buildX, buildY, width, height),
    upgradeEnergyCost(75) // Initialize Rocket-specific attribute (example value)
{
    hp = 50;
    maxHp = 200;              // Rocket max HP +50hp pour chaques etapes d'amelioration de la fusée
    broken = false;
    disabled = false;
    energyConsumption = 20;
    buildingCost = 0;
    level = 1;
    repairCost = 100;
}

Rocket::~Rocket() {}

int Rocket::getUpgradeEnergyCost() const {
    return upgradeEnergyCost;
}

void Rocket::setUpgradeEnergyCost(int cost) {
    upgradeEnergyCost = cost;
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

