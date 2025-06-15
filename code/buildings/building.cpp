#include "building.h"
#include "game.h"

Building::Building(Game* game, BuildingType buildType, int buildX, int buildY)
    : Obstacle(game, buildX, buildY)
{
    type = buildType;
}

/**
 * @brief Retourne le chemin vers la texture du bâtiment
 * @return Le chemin de la texture sous forme de QString
 */
QString Building::getPath() {
    return path;
}

/**
 * @brief Active ou désactive le bâtiment
 * @param state Nouvel état d'activation (true = désactivé, false = activé)
 */
void Building::setDisabledState(bool state) {
    disabled = state;
}

/**
 * @brief Répare le bâtiment en consommant de la matière
 * @return true si la réparation a réussi, false sinon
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
 * @brief Inflige des dégâts au bâtiment
 * @param amount Montant des dégâts à infliger
 */
void Building::receiveDamage(int amount) {
    hp -= amount;
    if (hp <= 0) {
        hp = 0;
        broken = true;
    }
}

/**
 * @brief Calcule la matière récupérée par le joueur lors de la destruction du bâtiment
 * @return La quantité de matière récupérée
 */
int Building::getUserDestroyResources() {
    broken = true;
    if (maxHp <= 0) return 0;
    double healthRatio = static_cast<double>(hp) / maxHp;
    double recoveryRatio = 0.75 * healthRatio;
    return static_cast<int>(buildingCost * recoveryRatio);
}

/**
 * @brief Calcule le coût en matière pour réparer le bâtiment
 * @return Le coût de réparation
 */
int Building::getRepairCost() {
    return maxHp - hp;
}

/**
 * @brief Obtient la santé actuelle du bâtiment
 * @return Les points de vie actuels
 */
int Building::getHp() {
    return hp;
}

/**
 * @brief Obtient la santé maximale du bâtiment
 * @return Les points de vie maximum
 */
int Building::getMaxHp() {
    return maxHp;
}

/**
 * @brief Indique si le bâtiment est détruit
 * @return true si détruit, false sinon
 */
bool Building::isBroken() {
    return broken;
}

/**
 * @brief Indique si le bâtiment est désactivé
 * @return true si désactivé, false sinon
 */
bool Building::isDisabled() {
    return disabled;
}

/**
 * @brief Obtient la consommation énergétique actuelle du bâtiment
 * @return La consommation d'énergie (0 si désactivé ou détruit)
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
 * @brief Obtient le coût de construction du bâtiment
 * @return Le coût en matière
 */
int Building::getBuildingCost() {
    return buildingCost;
}

/**
 * @brief Obtient le coût de mise à niveau du bâtiment
 * @return Le coût de l'amélioration
 */
int Building::getUpgradeCost() {
    return upgradeCost;
}

/**
 * @brief Obtient le niveau actuel du bâtiment
 * @return Le niveau (int)
 */
int Building::getLevel() {
    return level;
}

/**
 * @brief Obtient le type du bâtiment
 * @return Le type sous forme d'énumération BuildingType
 */
BuildingType Building::getType() {
    return type;
}

/**
 * @brief Obtient le nom du bâtiment en fonction de son type
 * @return Le nom du bâtiment (QString)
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
