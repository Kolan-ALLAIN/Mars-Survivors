#include "wall.h"
#include "game.h"

wall::wall(Game* game, int buildX, int buildY)
    : Building(game, WALL, buildX, buildY, 40, 40)
{
    buildingCost = DEFAULT_WALL_BUILDING_COST;
    energyConsumption = DEFAULT_WALL_ENERGY_CONSUMPTION;
    maxHp = DEFAULT_WALL_MAX_HP;
    hp = DEFAULT_WALL_HP;
    upgradeCost = DEFAULT_WALL_UPGRADE_COST;
    level = DEFAULT_WALL_LEVEL;

}

const int Building::DEFAULT_WALL_BUILDING_COST = 25;
const int Building::DEFAULT_WALL_ENERGY_CONSUMPTION = 0;
const int Building::DEFAULT_WALL_MAX_HP = 200;
const int Building::DEFAULT_WALL_HP = 200;
const int Building::DEFAULT_WALL_UPGRADE_COST = 50;
const int Building::DEFAULT_WALL_LEVEL = 1;

wall::~wall() {}

void wall::update(double dt)
{

}

bool wall::upgrade()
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
