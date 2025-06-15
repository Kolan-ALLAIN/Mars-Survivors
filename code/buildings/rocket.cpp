#include "rocket.h"
#include "game.h"

const int MAX_ROCKET_LEVEL = 4;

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

Rocket::~Rocket() {}

/**
 * @brief Rocket::update
 *
 * Mets à jour le bâtiment.
 *
 * @param dt La différence de temps écoulée entre la dernière frame et la frame actuelle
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
 * @brief Rocket::upgrade
 *
 * Améliore le bâtiment et récupère ses nouvelles valeurs.
 *
 * @return Un booléen indiquant si l'amélioration a bien eu lieu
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
