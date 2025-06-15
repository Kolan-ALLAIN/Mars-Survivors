#include "building.h"
#include "game.h"

/**
 * @brief Constructs a Building object.
 *
 * @param game Pointer to the game instance.
 * @param buildType Type of the building.
 * @param buildX X coordinate of the building.
 * @param buildY Y coordinate of the building.
 */
Building::Building(Game* game, BuildingType buildType, int buildX, int buildY)
    : Obstacle(game, buildX, buildY)
{
    type = buildType;
}

/**
 * @brief Returns the path to the building's texture.
 * @return The texture path as a QString.
 */
QString Building::getPath() {
    return path;
}

/**
 * @brief Sets the disabled state of the building.
 * @param state True to disable the building, false to enable it.
 */
void Building::setDisabledState(bool state) {
    disabled = state;
}

/**
 * @brief Repairs the building by consuming matter.
 *
 * If enough matter is available, restores hit points to max.
 *
 * @return True if repair was successful, false otherwise.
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
 * @brief Applies damage to the building.
 *
 * Decreases hit points and marks as broken if hp reaches zero.
 *
 * @param amount Amount of damage to apply.
 */
void Building::receiveDamage(int amount) {
    hp -= amount;
    if (hp <= 0) {
        hp = 0;
        broken = true;
    }
}

/**
 * @brief Calculates resources recovered when building is destroyed by user.
 *
 * Recovery amount is proportional to remaining health.
 *
 * @return Amount of matter recovered.
 */
int Building::getUserDestroyResources() {
    broken = true;
    if (maxHp <= 0) return 0;
    double healthRatio = static_cast<double>(hp) / maxHp;
    double recoveryRatio = 0.75 * healthRatio;
    return static_cast<int>(buildingCost * recoveryRatio);
}

/**
 * @brief Calculates the cost in matter required to repair the building.
 * @return The repair cost.
 */
int Building::getRepairCost() {
    return maxHp - hp;
}

/**
 * @brief Gets the current hit points of the building.
 * @return Current hp value.
 */
int Building::getHp() {
    return hp;
}

/**
 * @brief Gets the maximum hit points of the building.
 * @return Maximum hp value.
 */
int Building::getMaxHp() {
    return maxHp;
}

/**
 * @brief Checks if the building is broken (destroyed).
 * @return True if the building is broken, false otherwise.
 */
bool Building::isBroken() {
    return broken;
}

/**
 * @brief Checks if the building is disabled.
 * @return True if disabled, false otherwise.
 */
bool Building::isDisabled() {
    return disabled;
}

/**
 * @brief Gets the current energy consumption of the building.
 *
 * Returns 0 if the building is disabled or broken.
 *
 * @return Energy consumption value.
 */
int Building::getEnergyConsumption() {
    if (disabled || broken) {
        return 0;
    } else {
        return energyConsumption;
    }
}

/**
 * @brief Gets the construction cost of the building.
 * @return Cost in matter.
 */
int Building::getBuildingCost() {
    return buildingCost;
}

/**
 * @brief Gets the upgrade cost of the building.
 * @return Cost for upgrading.
 */
int Building::getUpgradeCost() {
    return upgradeCost;
}

/**
 * @brief Gets the current level of the building.
 * @return Level as an integer.
 */
int Building::getLevel() {
    return level;
}

/**
 * @brief Gets the type of the building.
 * @return The BuildingType enum value.
 */
BuildingType Building::getType() {
    return type;
}

/**
 * @brief Returns the name of the building based on its type.
 * @return Name of the building as QString.
 */
QString Building::getName() {
    switch (type) {
    case CANNON:                    return "Cannon";
    case SOLAR:                     return "Solar Panel";
    case EXTRACTOR:                 return "Extractor";
    case ROCKET:                    return "Rocket";
    case WALL:                      return "Wall";
    case MINIGUN:                   return "Minigun";
    case TESLA:                     return "Tesla";
    case GIGALASER:                 return "Giga Laser";
    case ROCKETLAUNCHER:            return "Rocket Launcher";
    case FLAMETHROWER:              return "Flamethrower";
    case SHOCKWAVEGRENADELAUNCHER: return "Shockwave Grenade Launcher";
    case SPADEFLOOR:                return "Spade Floor";
    default:                       return "???";
    }
}
