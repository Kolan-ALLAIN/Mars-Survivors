#include "gigalaser.h"
#include "game.h"

GigaLaser::GigaLaser(Game* game, int buildX, int buildY, Orientation orient)
    : Weapon(game, GIGALASER, buildX, buildY, orient)
{
    BuildingInfo info = game->getDb()->getBuildingInfo("gigalaser", 1);
    w = (orient == LEFT || orient == RIGHT) ? info.height: info.width;
    h = (orient == LEFT || orient == RIGHT) ? info.width: info.height;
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

GigaLaser::~GigaLaser() {}

/**
 * @brief GigaLaser::isFiring
 * @return Un booléen indiquant si le bâtiment est en train de tirer
 */
bool GigaLaser::isFiring() {
    return fire;
}

/**
 * @brief GigaLaser::setFire
 *
 * Permet d'activer ou de désactiver le tir du bâtiment.
 *
 * @param state Un booléen indiquant si le bâtiment doit tirer ou non.
 */
void GigaLaser::setFire(bool state) {
    fire = state;
}

/**
 * @brief Flamethrower::update
 *
 * Mets à jour le bâtiment.
 *
 * @param dt La différence de temps écoulée entre la dernière frame et la frame actuelle
 */
void GigaLaser::update(double dt) {
    // Return early if the building is broken or disabled
    if (broken || disabled) {
        return;
    }

    int laserBeamStartX = 0, laserBeamStartY = 0;
    int beamExtentX = 0, beamExtentY = 0; // The extent of the beam from its start point
    bool enemyInArea = false; // Indicates if at least one enemy is within the laser's range

    switch (orientation) {
        case UP:
            laserBeamStartX = x;
            laserBeamStartY = y - atkRange;
            beamExtentX = w;
            beamExtentY = atkRange;
            break;
        case RIGHT:
            laserBeamStartX = x + w;
            laserBeamStartY = y ;
            beamExtentX = atkRange;
            beamExtentY = h;
            break;
        case DOWN:
            laserBeamStartX = x ;
            laserBeamStartY = y + h;
            beamExtentX = w;
            beamExtentY = atkRange;
            break;
        case LEFT:
            laserBeamStartX = x - atkRange;
            laserBeamStartY = y ;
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
 * @brief GigaLaser::upgrade
 *
 * Améliore le bâtiment et récupère ses nouvelles valeurs.
 *
 * @return Un booléen indiquant si l'amélioration a bien eu lieu
 */
bool GigaLaser::upgrade() {
    if (gameRef->consumeMatter(upgradeCost + getRepairCost()) && level < 4) {
        BuildingInfo info = gameRef->getDb()->getBuildingInfo("gigalaser", level+1);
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
        BuildingInfo info2 = gameRef->getDb()->getBuildingInfo("gigalaser", level+2);
        upgradeCost = info2.building_cost;
        level = info.level;
        return true;
    }
    return false;
}
