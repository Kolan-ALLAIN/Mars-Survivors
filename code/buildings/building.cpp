#include "building.h"
#include "game.h"

Building::Building(Game* game, BuildingType buildType, int buildX, int buildY)
    : Obstacle(game, buildX, buildY)
{
    type = buildType;
}

/**
 * @brief Building::getPath
 * @return Le chemin vers la texture du bâtiment
 */
QString Building::getPath() {
    return path;
}

/**
 * @brief Building::setDisabledState
 *
 * Permet d'activer et de désactiver le bâtiment.
 *
 * @param state Un booléen indiquant le nouvel état du bâtiment
 */
void Building::setDisabledState(bool state) {
    disabled = state;
}

/**
 * @brief Building::repair
 *
 * Répare le bâtiment en consommant de la matière.
 *
 * @return Un booléen indiquant si la réparation a bien eu lieu
 */
bool Building::repair() {
    int cost = getRepairCost();
    if (gameRef->consumeMatter(cost)) {
        hp = maxHp;
        return true;
    }
    return false;
}

/**
 * @brief Building::receiveDamage
 *
 * Inflige des dégâts au bâtiments.
 *
 * @param amount Quantité de dégâts à infliger
 */
void Building::receiveDamage(int amount) {
    hp -= amount;
    if (hp <= 0) {
        hp = 0;
        broken = true;
    }
}

/**
 * @brief Building::getUserDestroyResources
 * @return La quantité de matière que le joueur recevra s'il vend le bâtiment
 */
int Building::getUserDestroyResources() {
    broken = true;
    if (maxHp <= 0) return 0;
    double healthRatio = static_cast<double>(hp) / maxHp;
    double recoveryRatio = 0.75 * healthRatio;
    return static_cast<int>(buildingCost * recoveryRatio);
}

/**
 * @brief Building::getRepairCost
 * @return La quantité de matière nécessaire pour réparer le bâtiment
 */
int Building::getRepairCost() {
    return maxHp - hp;
}

/**
 * @brief Building::getHp
 * @return La vie actuelle du bâtiment
 */
int Building::getHp() {
    return hp;
}

/**
 * @brief Building::getMaxHp
 * @return La vie maximum du bâtiment
 */
int Building::getMaxHp() {
    return maxHp;
}

/**
 * @brief Building::isBroken
 * @return Un booléen indiquant si le bâtiment est détruit
 */
bool Building::isBroken() {
    return broken;
}

/**
 * @brief Building::isDisabled
 * @return Un booléen indiquant si le bâtiment est désactivé
 */
bool Building::isDisabled() {
    return disabled;
}

/**
 * @brief Building::getEnergyConsumption
 * @return La consommation actuelle du bâtiment en énergie
 */
int Building::getEnergyConsumption() {
    if (disabled || broken) {
        return 0;
    }
    else {
        return energyConsumption;
    }
}

/**
 * @brief Building::getBuildingCost
 * @return Le coût de construction du bâtiment
 */
int Building::getBuildingCost() {
    return buildingCost;
}

/**
 * @brief Building::getUpgradeCost
 * @return Le coût d'amélioration du bâtiment
 */
int Building::getUpgradeCost() {
    return upgradeCost;
}

/**
 * @brief Building::getLevel
 * @return Le niveau actuel du bâtiment
 */
int Building::getLevel() {
    return level;
}

/**
 * @brief Building::getType
 * @return Le type du bâtiment
 */
BuildingType Building::getType() {
    return type;
}

/**
 * @brief Building::getName
 * @return Le nom du bâtiment
 */
QString Building::getName() {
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


