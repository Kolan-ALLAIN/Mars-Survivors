#include "building.h"

Building::Building(Game* game, int buildX, int buildY, int width, int height )
    : Obstacle(game, buildX, buildY, width, height )
{}


Building::~Building() {}

void Building::changeDisable()
{
    if(itsDisable==false)
    {
        itsDisable=true;
    }
    else
    {
        itsDisable=false;
    }
}

void Building::repair()
{
    hp=maxHp;
}

int Building::destructionResource()
{
    return buildingCost * (1-(hp/maxHp)) / 1.75 ;
}

int Building::getRepairCost()
{
    return repairCost;
}

int Building::getHp()
{
    return hp;
}

int Building::getMaxHp()
{
    return maxHp;
}

bool Building::isBroken()  {
    return itsBroken;
}

bool Building::isDisabled()  {
    return itsDisable;
}

int Building::getEnergyConsumption()  {
    return energyConsumption;
}

int Building::getBuildingCost()  {
    return buildingCost;
}

int Building::getUpgradeCost()  {
    return upgradeCost;
}

int Building::getLevel()  {
    return level;
}
