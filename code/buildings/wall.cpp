#include "wall.h"
#include "game.h"

wall::wall(Game* game, BuildingType type, int buildX, int buildY, int width, int height)
    : Building(game, type, buildX, buildY, width, height)
{
    buildingCost = 25;
    energyConsumption = 0;
    maxHp = 200;
    hp = 200;
    upgradeCost = 50;
    level = 1;

}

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
