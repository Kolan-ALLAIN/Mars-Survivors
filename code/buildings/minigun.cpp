#include "minigun.h"
#include "game.h"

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

Minigun::~Minigun() {}

/**
 * @brief Minigun::update
 *
 * Mets à jour le bâtiment.
 *
 * @param dt La différence de temps écoulée entre la dernière frame et la frame actuelle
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
        }
        else {
            atkDelay -= dt;
        }
    }
}

/**
 * @brief Minigun::shoot
 *
 * Tire un missile sur l'ennemi (si celui-ci existe).
 */
void Minigun::shoot() {
    if (!targetEnemy || !gameRef)
        return;
    int bulletW = 5;
    int bulletH = 5;

    int bulletX = x + w / 2 - bulletW / 2; // Par défaut : centre horizontal
    int bulletY = y + h / 2 - bulletH / 2; // Par défaut : centre vertical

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

    // Ajouter au jeu
    Bullet *bullet = new Bullet(gameRef,atkDmg, bulletX, bulletY, 10, 10, targetEnemy,level);
    gameRef->addProjectile(bullet);
}

/**
 * @brief Minigun::upgrade
 *
 * Améliore le bâtiment et récupère ses nouvelles valeurs.
 *
 * @return Un booléen indiquant si l'amélioration a bien eu lieu
 */
bool Minigun::upgrade() {
    if (gameRef->consumeMatter(upgradeCost + getRepairCost()) && level < 4) {
        BuildingInfo info = gameRef->getDb()->getBuildingInfo("minigun", level+1);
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
        BuildingInfo info2 = gameRef->getDb()->getBuildingInfo("minigun", level+2);
        upgradeCost = info2.building_cost;
        level = info.level;
        return true;
    }
    return false;
}
