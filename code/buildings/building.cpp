#include "building.h"
#include "game.h"

Building::Building(Game* game, BuildingType buildType, int buildX, int buildY)
    : Obstacle(game, buildX, buildY)
{
    type = buildType;
}

QString Building::getPath()
{
    return path;
}

void Building::setDisabledState(bool state) {
    disabled = state;
}

bool Building::repair() {
    int cost = getRepairCost();
    if (gameRef->consumeMatter(cost)) {
        hp = maxHp;
        return true;
    }
    return false;
}

void Building::receiveDamage(int amount) {
    hp -= amount;
    if (hp <= 0) {
        hp = 0;
        broken = true;
    }
}

int Building::getUserDestroyResources() {
    broken = true;
    if (maxHp <= 0) return 0;
    double healthRatio = static_cast<double>(hp) / maxHp;
    double recoveryRatio = 0.75 * healthRatio;
    return static_cast<int>(buildingCost * recoveryRatio);
}

int Building::getRepairCost() {
    return maxHp - hp;
}

int Building::getHp() {
    return hp;
}

int Building::getMaxHp() {
    return maxHp;
}

bool Building::isBroken() {
    return broken;
}

bool Building::isDisabled() {
    return disabled;
}

int Building::getEnergyConsumption() {
    if (disabled || broken) {
        return 0;
    }
    else {
        return energyConsumption;
    }
}

int Building::getBuildingCost() {
    return buildingCost;
}

int Building::getUpgradeCost() {
    return upgradeCost;
}

int Building::getLevel() {
    return level;
}

BuildingType Building::getType() {
    return type;
}

QString Building::getName()
{
    switch (type)
    {
    case CANNON:                    return "Cannon";                        break;
    case SOLAR:                     return "Solar Panel";                   break;
    case EXTRACTOR:                 return "Extractor";                     break;
    case ROCKET:                    return "Rocket";                        break;
    case WALL:                      return "Wall";                          break;
    case MINIGUN:                   return "Minigun";                       break;
    case TESLA:                     return "Tesla";                         break;
    case GIGALASER:                 return "Giga Laser";                    break;
    case ROCKETLAUNCHER:            return "Rocket Launcher";               break;
    case FLAMETHROWER:              return "Flamethrower";                  break;
    case SHOCKWAVEGRENADELAUNCHER:  return "Shockwave Grenade Launcher";    break;
    case SPADEFLOOR:                return "Spade Floor";                   break;
    default:                        return "???";                           break;
    }
}


