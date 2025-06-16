#include "extractor.h"
#include "game.h"

/**
 * @brief Constructs an Extractor building.
 *
 * Initializes the extractor with parameters fetched from the database.
 *
 * @param game Pointer to the game instance.
 * @param buildX X coordinate for building placement.
 * @param buildY Y coordinate for building placement.
 */
Extractor::Extractor(Game* game, int buildX, int buildY)
    : Production(game, EXTRACTOR, buildX, buildY) {
    BuildingInfo info = game->getDb()->getBuildingInfo("extractor", 1);
    w = info.width;
    h = info.height;
    delay = 1;
    defaultDelay = 1;
    buildingCost = info.building_cost;
    matterProd = info.matter_prod;
    energyConsumption = info.energy_consumption;
    hp = info.hp;
    maxHp = info.hp;
    level = info.level;
    type = info.type;
    BuildingInfo info2 = game->getDb()->getBuildingInfo("extractor", 2);
    upgradeCost = info2.building_cost;
    path = info.path;
}

/**
 * @brief Destructor.
 */
Extractor::~Extractor() {}

/**
 * @brief Updates the extractor's state.
 *
 * Handles matter production over time.
 *
 * @param dt Time elapsed since last update (in seconds).
 */
void Extractor::update(double dt) {
    if (broken || disabled) {
        return;
    }
    delay -= dt;
    if (delay <= 0) {
        delay += defaultDelay;
        matterStock += matterProd;
    }
}

/**
 * @brief Attempts to upgrade the extractor.
 *
 * Consumes matter required and updates building attributes if successful.
 *
 * @return True if upgrade was successful, false otherwise.
 */
bool Extractor::upgrade() {
    if (gameRef->consumeMatter(upgradeCost + getRepairCost()) && level < 4) {
        BuildingInfo info = gameRef->getDb()->getBuildingInfo("extractor", level + 1);
        path = info.path;
        matterProd = info.matter_prod;
        energyConsumption = info.energy_consumption;
        maxHp = info.hp;
        hp = info.hp;
        BuildingInfo info2 = gameRef->getDb()->getBuildingInfo("extractor", level + 2);
        upgradeCost = info2.building_cost;
        level = info.level;
        return true;
    }
    return false;
}
