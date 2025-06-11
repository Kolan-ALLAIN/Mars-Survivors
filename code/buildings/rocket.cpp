#include "rocket.h"
#include "game.h"

const int MAX_ROCKET_LEVEL = 4;

Rocket::Rocket(Game* game, int buildX, int buildY)
    : Building(game, ROCKET, buildX, buildY),
    upgradeEnergyCost(75) // Initialize Rocket-specific attribute (example value)
{
    d = new Database();

    BuildingInfo info = d->getBuildingInfo("rocket", 1);
    hp = info.hp;
    maxHp = info.hp;
    w = info.width;
    h = info.height;
    broken = false;
    disabled = false;
    energyConsumption = info.energy_consumption;
    buildingCost = info.building_cost;
    level = info.level;
    type = info.type;
    BuildingInfo info2 = d->getBuildingInfo("rocket", 2);
    upgradeCost = info2.building_cost;
    path = info.path;
}

Rocket::~Rocket() {
    delete d;
}

int Rocket::getUpgradeEnergyCost() const {
    return upgradeEnergyCost;
}

void Rocket::setUpgradeEnergyCost(int cost) {
    upgradeEnergyCost = cost;
}

void Rocket::update(double dt) {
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
