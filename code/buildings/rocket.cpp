#include "rocket.h"
#include "game.h"

const int MAX_ROCKET_LEVEL = 4;

/**
 * @brief Constructor for the Rocket building.
 *
 * Initializes the Rocket with data from the building database at level 1.
 *
 * @param game Pointer to the current game instance.
 * @param buildX X coordinate where the Rocket is built.
 * @param buildY Y coordinate where the Rocket is built.
 */
Rocket::Rocket(Game* game, int buildX, int buildY)
    : Building(game, ROCKET, buildX, buildY)
{
    BuildingInfo info = game->getDb()->getBuildingInfo("rocket", 1);
    hp = info.hp;
    maxHp = info.hp;
    w = info.width;
    h = info.height;
    energyConsumption = info.energy_consumption;
    buildingCost = info.building_cost;
    level = info.level;
    type = info.type;
    BuildingInfo info2 = game->getDb()->getBuildingInfo("rocket", 2);
    upgradeCost = info2.building_cost;
    path = info.path;
}

/**
 * @brief Destructor for the Rocket building.
 */
Rocket::~Rocket() {}

/**
 * @brief Updates the Rocket building state.
 *
 * This method should implement Rocket-specific update logic such as:
 * - Countdown to launch
 * - Checking launch conditions
 * - Consuming resources over time
 * - Handling animations
 *
 * @param dt The elapsed time since the last frame (delta time).
 */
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

/**
 * @brief Upgrades the Rocket building to the next level.
 *
 * Updates the Rocket's attributes based on the new level if resources are available.
 *
 * @return True if the upgrade succeeded, false otherwise.
 */
bool Rocket::upgrade() {
    if (gameRef->consumeMatter(upgradeCost + getRepairCost()) && level < 4) {
        BuildingInfo info = gameRef->getDb()->getBuildingInfo("rocket", level+1);
        path = info.path;
        buildingCost += info.building_cost;
        energyConsumption = info.energy_consumption;
        maxHp = info.hp;
        hp = info.hp;
        BuildingInfo info2 = gameRef->getDb()->getBuildingInfo("rocket", level+2);
        upgradeCost = info2.building_cost;
        level = info.level;
        return true;
    }
    return false;
}
