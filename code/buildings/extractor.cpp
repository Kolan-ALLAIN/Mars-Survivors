#include "extractor.h"
#include "game.h"

Extractor::Extractor(Game* game, int buildX, int buildY)
    : Production(game, EXTRACTOR, buildX, buildY) {
    BuildingInfo info = game->getDb()->getBuildingInfo("extractor",1);
    w = info.width;
    h = info.height;
    delay = 1;
    defaultDelay = 1;
    matterProd = info.matter_prod;
    energyConsumption = info.energy_consumption;
    hp = info.hp;
    maxHp = info.hp;
    level = info.level;
    type = info.type;
    BuildingInfo info2 = game->getDb()->getBuildingInfo("extractor",2);
    upgradeCost = info2.building_cost;
    path = info.path;
}







const double Building::DEFAULT_EXTRACTOR_DELAY = 1.0;
const double Building::DEFAULT_EXTRACTOR_ATK_DELAY = 1.0;
const int Building::DEFAULT_EXTRACTOR_MATTER_PROD = 10;
const int Building::DEFAULT_EXTRACTOR_ENERGY_CONSUMPTION = 5;
const int Building::DEFAULT_EXTRACTOR_HP = 40;
const int Building::DEFAULT_EXTRACTOR_MAX_HP = 40;
const int Building::DEFAULT_EXTRACTOR_LEVEL = 1;
const int Building::DEFAULT_EXTRACTOR_UPGRADE_COST = 150;
const int Building::DEFAULT_EXTRACTOR_BUILDING_COST = 120;

Extractor::~Extractor() {}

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

bool Extractor::upgrade() {
    if (gameRef->consumeMatter(upgradeCost + getRepairCost()) && level < 4) {
        BuildingInfo info = gameRef->getDb()->getBuildingInfo("extractor", level+1);
        path = info.path;
        matterProd = info.matter_prod;
        energyConsumption = info.energy_consumption;
        maxHp = info.hp;
        hp = info.hp;
        BuildingInfo info2 = gameRef->getDb()->getBuildingInfo("extractor", level+2);
        upgradeCost = info2.building_cost;
        level = info.level;
        return true;
    }
    return false;
}
