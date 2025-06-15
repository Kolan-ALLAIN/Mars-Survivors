#include "shockwavegrenadelauncher.h"
#include "game.h"

/**
 * @brief Constructor for the ShockwaveGrenadeLauncher weapon.
 *
 * Initializes the ShockwaveGrenadeLauncher with its attributes from the building database at level 1.
 *
 * @param game Pointer to the current game instance.
 * @param buildX X coordinate where the ShockwaveGrenadeLauncher is built.
 * @param buildY Y coordinate where the ShockwaveGrenadeLauncher is built.
 * @param orient The orientation of the ShockwaveGrenadeLauncher.
 */
ShockwaveGrenadeLauncher::ShockwaveGrenadeLauncher(Game* game, int buildX, int buildY, Orientation orient)
    : Weapon(game, SHOCKWAVEGRENADELAUNCHER, buildX, buildY,orient)
{
    BuildingInfo info = game->getDb()->getBuildingInfo("shockwave_launcher",1);
    w = info.width;
    h = info.height;
    defaultDelay = info.atk_delay;
    atkDmg = info.atk_dmg;
    atkDelay = info.atk_delay;
    atkAngle = info.atk_angle;
    atkRange = info.atk_range;
    atkRadius = info.atk_radius;
    firingCost = info.atk_cost;
    buildingCost = info.building_cost;
    energyConsumption = info.energy_consumption;
    maxHp = info.hp;
    hp = info.hp;
    BuildingInfo info2 = game->getDb()->getBuildingInfo("shockwave_launcher",2);
    upgradeCost = info2.building_cost;
    level = info.level;
    locateNearestEnemy();
    path = info.path;
}

/**
 * @brief Destructor for the ShockwaveGrenadeLauncher weapon.
 */
ShockwaveGrenadeLauncher::~ShockwaveGrenadeLauncher() {}

/**
 * @brief Updates the ShockwaveGrenadeLauncher building state.
 *
 * Handles target acquisition, attack cooldown, and firing logic.
 *
 * @param dt Time elapsed since last frame (delta time).
 */
void ShockwaveGrenadeLauncher::update(double dt) {
    if (!broken && !disabled) {
        if (targetEnemy == nullptr || targetEnemy->isDead()) {
            locateNearestEnemy();
        }
        if (atkDelay - dt <= 0) {
            if (targetEnemy != nullptr && !targetEnemy->isDead() && gameRef->consumeMatter(firingCost)) {
                atkDelay = defaultDelay;
                shoot();
            }
        }
        else {
            atkDelay -= dt;
        }
    }
}

/**
 * @brief Fires a shockwave grenade at the target enemy.
 *
 * The grenade deals area damage and applies a shockwave effect that pushes enemies away.
 * Does nothing if there is no target or game context.
 */
void ShockwaveGrenadeLauncher::shoot()
{
    if (!targetEnemy || !gameRef)
        return; // Safety check: no target or no game context

    int bulletW = 8;
    int bulletH = 8;

    int bulletX = x + w / 2 - bulletW / 2; // Default horizontal center
    int bulletY = y + h / 2 - bulletH / 2; // Default vertical center

    // Create and add the shockwave grenade projectile to the game
    ShockwaveGrenade * aShockwaveGrenade = new ShockwaveGrenade(gameRef, atkDmg, bulletX, bulletY, 10, 10, targetEnemy, level);
    gameRef->addProjectile(aShockwaveGrenade);
}

/**
 * @brief Upgrades the ShockwaveGrenadeLauncher building.
 *
 * Updates attributes and costs if upgrade conditions are met.
 *
 * @return True if upgrade succeeded, false otherwise.
 */
bool ShockwaveGrenadeLauncher::upgrade() {
    if (gameRef->consumeMatter(upgradeCost + getRepairCost()) && level < 4) {
        BuildingInfo info = gameRef->getDb()->getBuildingInfo("shockwave_launcher", level+1);
        path = info.path;
        defaultDelay = info.atk_delay;
        atkDmg = info.atk_dmg;
        atkDelay = info.atk_delay;
        atkAngle = info.atk_angle;
        atkRange = info.atk_range;
        atkRadius = info.atk_radius;
        firingCost = info.atk_cost;
        buildingCost = info.building_cost;
        energyConsumption = info.energy_consumption;
        maxHp = info.hp;
        hp = info.hp;
        BuildingInfo info2 = gameRef->getDb()->getBuildingInfo("shockwave_launcher", level+2);
        upgradeCost = info2.building_cost;
        level = info.level;
        return true;
    }
    return false;
}

/**
 * @brief Locates the nearest enemy within attack range.
 *
 * Scans all enemies in range and sets the closest one as the current target.
 *
 * @return True if a target enemy was found, false otherwise.
 */
bool ShockwaveGrenadeLauncher::locateNearestEnemy() {
    Enemy *tmpEnemy = nullptr;
    float tmpDist = atkRange * atkRange;
    float centerX = x + w / 2.0, centerY = y + h / 2.0;

    // Get enemies within range
    std::vector<Enemy *> *enemies = gameRef->getEnemies(centerX, centerY, atkRange);
    for (Enemy* enemy : *enemies) {
        if (!enemy || enemy->isDead()) continue;

        float enemyCenterX = enemy->getX() + enemy->getWidth() / 2.0;
        float enemyCenterY = enemy->getY() + enemy->getHeight() / 2.0;
        float dx = enemyCenterX - centerX;
        float dy = enemyCenterY - centerY;
        float dist = dx * dx + dy * dy;

        if (dist < tmpDist) {
            tmpDist = dist;
            tmpEnemy = enemy;
        }
    }
    delete enemies;

    if (tmpEnemy) {
        targetEnemy = tmpEnemy;
        return true;
    }
    return false;
}
