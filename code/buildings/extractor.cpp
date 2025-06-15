#include "extractor.h"
#include "game.h"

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

Extractor::~Extractor() {}

/**
 * @brief Met à jour l'état de l'extracteur
 *
 * Gère la production de matière en fonction du temps.
 *
 * @param dt Temps écoulé depuis la dernière mise à jour (en secondes)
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
 * @brief Améliore l'extracteur si possible
 *
 * Consomme la matière nécessaire et met à jour les attributs du bâtiment.
 *
 * @return true si l'amélioration a réussi, false sinon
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
