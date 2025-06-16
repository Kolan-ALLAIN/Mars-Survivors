#include "cannon.h"
#include "game.h"

/**
 * @brief Constructs a Cannon building.
 *
 * Initializes the cannon with parameters fetched from the database.
 *
 * @param game Pointer to the game instance.
 * @param buildX X coordinate for the building's placement.
 * @param buildY Y coordinate for the building's placement.
 * @param orient Orientation the cannon faces.
 */
Cannon::Cannon(Game* game, int buildX, int buildY, Orientation orient)
    : Weapon(game, CANNON, buildX, buildY, orient)
{
    BuildingInfo info = game->getDb()->getBuildingInfo("cannon", 1);
    path = info.path;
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
    BuildingInfo info2 = game->getDb()->getBuildingInfo("cannon", 2);
    upgradeCost = info2.building_cost;
    level = info.level;
    locateNearestEnemy();
}

/**
 * @brief Destructor.
 */
Cannon::~Cannon() {}

/**
 * @brief Updates the cannon's state.
 *
 * Manages targeting, firing cooldown, and shooting logic.
 *
 * @param dt Time elapsed since last update (in seconds).
 */
void Cannon::update(double dt) {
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
 * @brief Shoots a projectile towards the targeted enemy.
 *
 * Creates a Bullet object at the correct position based on orientation,
 * then adds it to the game’s projectile list.
 */
void Cannon::shoot() {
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

    Bullet* bullet = new Bullet(gameRef, atkDmg, bulletX, bulletY, bulletW, bulletH, targetEnemy, level);
    gameRef->addProjectile(bullet);
}

/**
 * @brief Attempts to upgrade the cannon to the next level.
 *
 * Checks if the player has enough resources (matter) and upgrades the building.
 *
 * @return true if upgrade succeeded, false otherwise.
 */
bool Cannon::upgrade() {
    if (gameRef->consumeMatter(upgradeCost + getRepairCost()) && level < 4) {
        BuildingInfo info = gameRef->getDb()->getBuildingInfo("cannon", level + 1);
        path = info.path;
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
        BuildingInfo info2 = gameRef->getDb()->getBuildingInfo("cannon", level + 2);
        upgradeCost = info2.building_cost;
        level = info.level;
        return true;
    }
    return false;
}
