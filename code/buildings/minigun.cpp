#include "minigun.h"
#include "game.h"

/**
 * @brief Constructor for the Minigun class.
 *
 * Initializes a Minigun turret with level 1 data from the database.
 *
 * @param game Pointer to the game instance.
 * @param buildX X coordinate for building placement.
 * @param buildY Y coordinate for building placement.
 * @param orient Orientation of the turret.
 */
Minigun::Minigun(Game* game, int buildX, int buildY, Orientation orient)
    : Weapon(game, MINIGUN, buildX, buildY, orient)
{
    BuildingInfo info = game->getDb()->getBuildingInfo("minigun", 1);
    w = info.width;
    h = info.height;
    atkDmg = info.atk_dmg;
    defaultDelay = info.atk_delay;
    atkDelay = info.atk_delay;
    atkAngle = info.atk_angle;
    atkRange = info.atk_range;
    firingCost = info.atk_cost;
    buildingCost = info.building_cost;
    energyConsumption = info.energy_consumption;
    maxHp = info.hp;
    hp = info.hp;

    BuildingInfo info2 = game->getDb()->getBuildingInfo("minigun", 2);
    upgradeCost = info2.building_cost;

    level = info.level;
    path = info.path;

    locateNearestEnemy();
}

/**
 * @brief Destructor for the Minigun class.
 */
Minigun::~Minigun() {}

/**
 * @brief Updates the turret state.
 *
 * Handles enemy searching, firing cooldown, and shooting if conditions are met.
 *
 * @param dt Time elapsed since last update (delta time).
 */
void Minigun::update(double dt) {
    if (!broken && !disabled) {
        if (targetEnemy == nullptr || targetEnemy->isDead()) {
            locateNearestEnemy();
        }

        if (atkDelay - dt <= 0) {
            if (targetEnemy != nullptr && !targetEnemy->isDead() && gameRef->consumeMatter(firingCost)) {
                atkDelay = defaultDelay;
                shoot();
            }
        } else {
            atkDelay -= dt;
        }
    }
}

/**
 * @brief Shoots a bullet toward the targeted enemy.
 *
 * Creates a Bullet instance positioned according to turret orientation,
 * and adds it to the game projectiles.
 */
void Minigun::shoot() {
    if (!targetEnemy || !gameRef)
        return;

    int bulletW = 5;
    int bulletH = 5;

    int bulletX = x + w / 2 - bulletW / 2;
    int bulletY = y + h / 2 - bulletH / 2;

    switch (orientation) {
    case UP:
        bulletY = y - bulletH;
        break;
    case DOWN:
        bulletY = y + h;
        break;
    case LEFT:
        bulletX = x - bulletW;
        break;
    case RIGHT:
        bulletX = x + w;
        break;
    }

    Bullet *bullet = new Bullet(gameRef, atkDmg, bulletX, bulletY, 10, 10, targetEnemy, level);
    gameRef->addProjectile(bullet);
}

/**
 * @brief Upgrades the turret to the next level.
 *
 * Updates Minigun stats based on the next level data.
 *
 * @return true if the upgrade succeeded, false otherwise.
 */
bool Minigun::upgrade() {
    if (gameRef->consumeMatter(upgradeCost + getRepairCost()) && level < 4) {
        BuildingInfo info = gameRef->getDb()->getBuildingInfo("minigun", level + 1);
        path = info.path;
        defaultDelay = info.atk_delay;
        atkDmg = info.atk_dmg;
        atkDelay = info.atk_delay;
        atkAngle = info.atk_angle;
        atkRange = info.atk_range;
        firingCost = info.atk_cost;
        buildingCost = info.building_cost;
        energyConsumption = info.energy_consumption;
        maxHp = info.hp;
        hp = info.hp;

        BuildingInfo info2 = gameRef->getDb()->getBuildingInfo("minigun", level + 2);
        upgradeCost = info2.building_cost;

        level = info.level;
        return true;
    }
    return false;
}
