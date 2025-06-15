#include "gigalaser.h"
#include "game.h"

/**
 * @brief Constructs a GigaLaser building.
 *
 * Initializes a GigaLaser with level 1 stats from the database,
 * and sets its dimensions according to the orientation.
 *
 * @param game Pointer to the game instance.
 * @param buildX X coordinate of the building.
 * @param buildY Y coordinate of the building.
 * @param orient Initial orientation of the building.
 */
GigaLaser::GigaLaser(Game* game, int buildX, int buildY, Orientation orient)
    : Weapon(game, GIGALASER, buildX, buildY, orient)
{
    BuildingInfo info = game->getDb()->getBuildingInfo("gigalaser", 1);
    w = (orient == LEFT || orient == RIGHT) ? info.height : info.width;
    h = (orient == LEFT || orient == RIGHT) ? info.width : info.height;
    atkDmg = info.atk_dmg;
    defaultDelay = info.atk_delay;
    atkDelay = info.atk_delay;
    atkRange = info.atk_range;
    fire = false;
    firingCost = info.atk_cost;
    buildingCost = info.building_cost;
    energyConsumption = info.energy_consumption;
    maxHp = info.hp;
    hp = info.hp;

    BuildingInfo info2 = game->getDb()->getBuildingInfo("gigalaser", 2);
    upgradeCost = info2.building_cost;
    level = info.level;
    path = info.path;
}

/**
 * @brief Destructor.
 */
GigaLaser::~GigaLaser() {}

/**
 * @brief Returns whether the GigaLaser is currently firing.
 *
 * @return true if firing, false otherwise.
 */
bool GigaLaser::isFiring() {
    return fire;
}

/**
 * @brief Sets the firing state of the GigaLaser.
 *
 * @param state true to enable firing, false to disable.
 */
void GigaLaser::setFire(bool state) {
    fire = state;
}

/**
 * @brief Updates the GigaLaser state.
 *
 * Called each frame; this method handles:
 * - Detecting enemies in the laser's attack zone,
 * - Dealing damage if firing,
 * - Managing cooldown between shots,
 * - Activating or deactivating firing depending on enemy presence,
 * - Creating visual effects for the laser beam.
 *
 * @param dt Time elapsed since last update (in seconds).
 */
void GigaLaser::update(double dt) {
    if (broken || disabled) {
        return;
    }

    int laserBeamStartX = 0, laserBeamStartY = 0;
    int beamExtentX = 0, beamExtentY = 0; // Laser beam dimensions
    bool enemyInArea = false; // Whether any enemy is in the laser area

    switch (orientation) {
    case UP:
        laserBeamStartX = x;
        laserBeamStartY = y - atkRange;
        beamExtentX = w;
        beamExtentY = atkRange;
        break;
    case RIGHT:
        laserBeamStartX = x + w;
        laserBeamStartY = y;
        beamExtentX = atkRange;
        beamExtentY = h;
        break;
    case DOWN:
        laserBeamStartX = x;
        laserBeamStartY = y + h;
        beamExtentX = w;
        beamExtentY = atkRange;
        break;
    case LEFT:
        laserBeamStartX = x - atkRange;
        laserBeamStartY = y;
        beamExtentX = atkRange;
        beamExtentY = h;
        break;
    }

    QRect laserDetectionRect(laserBeamStartX, laserBeamStartY, beamExtentX, beamExtentY);
    for (auto enemy : *gameRef->getEnemies()) {
        if (!enemy || enemy->isDead()) continue;

        QRect enemyRect(enemy->getX(), enemy->getY(), enemy->getWidth(), enemy->getHeight());
        if (laserDetectionRect.intersects(enemyRect)) {
            enemyInArea = true;
            if (fire) {
                enemy->receiveDamage(atkDmg);
            }
        }
    }

    if (atkDelay > 0.0) {
        atkDelay -= dt;
    }
    else if (!enemyInArea) {
        fire = false;
    }
    else {
        fire = !fire;
        atkDelay += defaultDelay;
        if (orientation == RIGHT || orientation == LEFT) {
            gameRef->addLaser(laserDetectionRect.translated(-10, 10), atkDelay);
        }
        else {
            gameRef->addLaser(laserDetectionRect, atkDelay);
        }
    }
}

/**
 * @brief Upgrades the GigaLaser to the next level.
 *
 * Consumes the necessary resources, updates stats and costs,
 * and increments the building's level.
 *
 * @return true if upgrade succeeded, false otherwise (insufficient resources or max level reached).
 */
bool GigaLaser::upgrade() {
    if (gameRef->consumeMatter(upgradeCost + getRepairCost()) && level < 4) {
        BuildingInfo info = gameRef->getDb()->getBuildingInfo("gigalaser", level + 1);
        path = info.path;
        atkDmg = info.atk_dmg;
        defaultDelay = info.atk_delay;
        atkDelay = info.atk_delay;
        atkRange = info.atk_range;
        firingCost = info.atk_cost;
        buildingCost = info.building_cost;
        energyConsumption = info.energy_consumption;
        maxHp = info.hp;
        hp = info.hp;
        BuildingInfo info2 = gameRef->getDb()->getBuildingInfo("gigalaser", level + 2);
        upgradeCost = info2.building_cost;
        level = info.level;
        return true;
    }
    return false;
}
