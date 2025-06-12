#include "wall.h"
#include "game.h"
#include "global.h"

Wall::Wall(Game* game, int buildX, int buildY)
    : Building(game, WALL, buildX, buildY)
{
    d = new Database();

    BuildingInfo info = d->getBuildingInfo("wall", 1);
    w = info.width;
    h = info.height;
    buildingCost = info.building_cost;
    energyConsumption = info.energy_consumption;
    maxHp = info.hp;
    hp = info.hp;

    BuildingInfo info2 = d->getBuildingInfo("wall", 2);
    upgradeCost = DEFAULT_WALL_UPGRADE_COST;
    level = info.level;
    path = info.path;
}

const int Building::DEFAULT_WALL_BUILDING_COST = 25;
const int Building::DEFAULT_WALL_ENERGY_CONSUMPTION = 0;
const int Building::DEFAULT_WALL_MAX_HP = 200;
const int Building::DEFAULT_WALL_HP = 200;
const int Building::DEFAULT_WALL_UPGRADE_COST = 50;
const int Building::DEFAULT_WALL_LEVEL = 1;

Wall::~Wall() {
    delete d;
}

void Wall::update(double dt) {}

bool Wall::upgrade()
{
    if (gameRef->consumeMatter(upgradeCost))
    {
        // Coefficient logarithmique décroissant
        double factor = 1.0 + (1.75 / std::log(level + 2));  // log(2) ≈ 0.69 → factor ≈ 3.5 au niveau 1
        int temp = maxHp;
        maxHp += 20;
        hp += maxHp-temp;
        level += 1;
        upgradeCost*=factor;
        return true;
    }
    return false;
}
