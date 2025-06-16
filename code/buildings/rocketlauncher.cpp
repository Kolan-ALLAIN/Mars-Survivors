#include "rocketlauncher.h"
#include "game.h"

/**
 * @brief Constructor for the RocketLauncher weapon.
 *
 * Initializes the RocketLauncher with its attributes from the building database at level 1.
 *
 * @param game Pointer to the current game instance.
 * @param buildX X coordinate where the RocketLauncher is built.
 * @param buildY Y coordinate where the RocketLauncher is built.
 * @param orient The orientation of the RocketLauncher.
 */
RocketLauncher::RocketLauncher(Game* game, int buildX, int buildY, Orientation orient)
    : Weapon(game, ROCKETLAUNCHER, buildX, buildY,orient)
{
    BuildingInfo info = game->getDb()->getBuildingInfo("rocket_launcher", 1);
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
    BuildingInfo info2 = game->getDb()->getBuildingInfo("rocket_launcher", 2);
    upgradeCost = info2.building_cost;
    level = info.level;
    locateNearestEnemy();
    path = info.path;
}

/**
 * @brief Destructor for the RocketLauncher weapon.
 */
RocketLauncher::~RocketLauncher() {}

/**
 * @brief Updates the RocketLauncher building state.
 *
 * Handles target acquisition, attack delay countdown, and firing logic.
 *
 * @param dt The elapsed time since the last frame (delta time).
 */
void RocketLauncher::update(double dt) {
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
 * @brief Fires a rocket at the current target enemy.
 *
 * The rocket causes area damage around the target.
 * Does nothing if there is no target or no game context.
 */
void RocketLauncher::shoot()
{
    if (!targetEnemy || !gameRef)
        return; // Safety check: no target or no game context

    int bulletW = 8;
    int bulletH = 8;

    int bulletX = x + w / 2 - bulletW / 2; // Default horizontal center
    int bulletY = y + h / 2 - bulletH / 2; // Default vertical center

    // Create and add the missile projectile to the game
    Missile *missile = new Missile(gameRef, atkDmg, bulletX, bulletY, 10, 10, targetEnemy, level);
    gameRef->addProjectile(missile);
}

/**
 * @brief Upgrades the RocketLauncher building to the next level.
 *
 * Updates the RocketLauncher's attributes and upgrade cost if the player has enough resources.
 *
 * @return True if the upgrade was successful, false otherwise.
 */
bool RocketLauncher::upgrade() {
    if (gameRef->consumeMatter(upgradeCost + getRepairCost()) && level < 4) {
        BuildingInfo info = gameRef->getDb()->getBuildingInfo("rocket_launcher", level+1);
        path = info.path;
        atkDmg = info.atk_dmg;
        defaultDelay = info.atk_delay;
        atkDelay = info.atk_delay;
        atkAngle = info.atk_angle;
        atkRange = info.atk_range;
        atkRadius = info.atk_radius;
        firingCost = info.atk_cost;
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

/**
 * @brief Locates the nearest enemy within attack range.
 *
 * Scans all enemies in range and sets the closest one as the target.
 *
 * @return True if an enemy was found, false otherwise.
 */
bool RocketLauncher::locateNearestEnemy() {
    Enemy *tmpEnemy = nullptr;
    float tmpDist = atkRange * atkRange;
    float centerX = x + w / 2.0, centerY = y + h / 2.0;

    // Get enemies within attack range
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
