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

const int Building::DEFAULT_WALL_BUILDING_COST = 25;
const int Building::DEFAULT_WALL_ENERGY_CONSUMPTION = 0;
const int Building::DEFAULT_WALL_MAX_HP = 200;
const int Building::DEFAULT_WALL_HP = 200;
const int Building::DEFAULT_WALL_UPGRADE_COST = 50;
const int Building::DEFAULT_WALL_LEVEL = 1;

Wall::~Wall() {}

void Wall::update(double dt) {}

bool Wall::upgrade()
{
    if (gameRef->consumeMatter(upgradeCost + getRepairCost()) && level < 4) {
        BuildingInfo info = gameRef->getDb()->getBuildingInfo("rocket_launcher", level+1);
        path = info.path;
        buildingCost = info.building_cost;
        energyConsumption = info.energy_consumption;
        maxHp = info.hp;
        hp = info.hp;
        BuildingInfo info2 = gameRef->getDb()->getBuildingInfo("rocket_launcher", level+2);
        upgradeCost = info2.building_cost;
        level = info.level;
        return true;
    }
    return false;
}
