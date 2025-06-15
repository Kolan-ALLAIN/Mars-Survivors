#include "solarpanel.h"
#include "game.h"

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

SolarPanel::~SolarPanel() {}

/**
 * @brief SolarPanel::update
 *
 * Mets à jour le bâtiment.
 *
 * @param dt La différence de temps écoulée entre la dernière frame et la frame actuelle
 */
void SolarPanel::update(double dt) {}

/**
 * @brief SolarPanel::upgrade
 *
 * Améliore un bâtiment et récupère ses nouvelles valeurs.
 *
 * @return Un booléen indiquant si l'amélioration a bien eu lieu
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
