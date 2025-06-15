#include "solarpanel.h"
#include "game.h"

/**
 * @brief Constructor for the SolarPanel production building.
 *
 * Initializes the solar panel attributes from the building database at level 1.
 *
 * @param game Pointer to the current game instance.
 * @param buildX X coordinate where the SolarPanel is built.
 * @param buildY Y coordinate where the SolarPanel is built.
 */
SolarPanel::SolarPanel(Game* game, int buildX, int buildY)
    : Production(game, SOLAR, buildX, buildY)
{
    BuildingInfo info = game->getDb()->getBuildingInfo("solar_panel", 1);
    energyProd = info.energy_prod;
    energyConsumption = info.energy_consumption;
    w = info.width;
    h = info.height;
    hp = info.hp;
    maxHp = info.hp;
    level = info.level;
    type = info.type;
    BuildingInfo info2 = game->getDb()->getBuildingInfo("solar_panel", 2);
    upgradeCost = info2.building_cost;
    path = info.path;
}

/**
 * @brief Destructor for the SolarPanel building.
 */
SolarPanel::~SolarPanel() {}

/**
 * @brief Updates the SolarPanel building state.
 *
 * Currently does nothing, but can be used to update energy production or other logic over time.
 *
 * @param dt Time elapsed since last frame (delta time).
 */
void SolarPanel::update(double dt) {}

/**
 * @brief Upgrades the SolarPanel building.
 *
 * Updates building attributes and costs if upgrade conditions are met.
 *
 * @return True if upgrade succeeded, false otherwise.
 */
bool SolarPanel::upgrade() {
    if (gameRef->consumeMatter(upgradeCost + getRepairCost()) && level < 4) {
        BuildingInfo info = gameRef->getDb()->getBuildingInfo("solar_panel", level+1);
        path = info.path;
        energyProd = info.energy_prod;
        buildingCost = info.building_cost;
        energyConsumption = info.energy_consumption;
        maxHp = info.hp;
        hp = info.hp;
        BuildingInfo info2 = gameRef->getDb()->getBuildingInfo("solar_panel", level+2);
        upgradeCost = info2.building_cost;
        level = info.level;
        return true;
    }
    return false;
}
