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

const int Building::DEFAULT_SOLAR_PANEL_HP = 40;
const int Building::DEFAULT_SOLAR_PANEL_MAX_HP = 40;
const int Building::DEFAULT_SOLAR_PANEL_ENERGY_PROD = 20;
const int Building::DEFAULT_SOLAR_PANEL_LEVEL = 1;
const int Building::DEFAULT_SOLAR_PANEL_UPGRADE_COST = 150;
const int Building::DEFAULT_SOLAR_PANEL_BUILDING_COST = 100;

SolarPanel::~SolarPanel() {}

void SolarPanel::update(double dt) {}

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
