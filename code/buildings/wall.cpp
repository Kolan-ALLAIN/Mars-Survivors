#include "wall.h"
#include "game.h"
#include "global.h"

Wall::Wall(Game* game, int buildX, int buildY)
    : Building(game, WALL, buildX, buildY)
{
    BuildingInfo info = game->getDb()->getBuildingInfo("wall", 1);
    w = info.width;
    h = info.height;
    buildingCost = info.building_cost;
    energyConsumption = info.energy_consumption;
    maxHp = info.hp;
    hp = info.hp;
    BuildingInfo info2 = game->getDb()->getBuildingInfo("wall", 2);
    upgradeCost = info2.building_cost;
    level = info.level;
    path = info.path;
}

Wall::~Wall() {}

/**
 * @brief Wall::update
 *
 * Mets à jour le bâtiment (mais comme c'est juste un mur bah il se passe rien).
 *
 * @param dt La différence de temps écoulée entre la dernière frame et la frame actuelle
 */
void Wall::update(double dt) {}

/**
 * @brief Wall::upgrade
 *
 * Améliore le bâtiment et récupère ses nouvelles valeurs.
 *
 * @return Un booléen indiquant si l'amélioration a bien eu lieu
 */
bool Wall::upgrade() {
    if (gameRef->consumeMatter(upgradeCost + getRepairCost()) && level < 4) {
        BuildingInfo info = gameRef->getDb()->getBuildingInfo("wall", level+1);
        path = info.path;
        buildingCost = info.building_cost;
        energyConsumption = info.energy_consumption;
        maxHp = info.hp;
        hp = info.hp;
        BuildingInfo info2 = gameRef->getDb()->getBuildingInfo("wall", level+2);
        upgradeCost = info2.building_cost;
        level = info.level;
        return true;
    }
    return false;
}
