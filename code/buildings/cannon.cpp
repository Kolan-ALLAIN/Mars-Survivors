#include "cannon.h"
#include "game.h"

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

Cannon::~Cannon() {}

/**
 * @brief Met à jour l'état du canon
 *
 * Vérifie la cible et effectue le tir si possible.
 *
 * @param dt Le temps écoulé depuis la dernière mise à jour (en secondes)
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
 * @brief Tire un projectile vers l'ennemi ciblé
 *
 * Crée un objet Bullet et l'ajoute au jeu.
 */
void Cannon::shoot() {
    if (!targetEnemy || !gameRef)
        return; // Pas de cible ou pas de contexte de jeu

    // Dimensions du projectile (ajustables)
    int bulletW = 5;
    int bulletH = 5;

    int bulletX = x + w / 2 - bulletW / 2; // Centre horizontal par défaut
    int bulletY = y + h / 2 - bulletH / 2; // Centre vertical par défaut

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

    // Création du projectile et ajout au jeu
    Bullet *bullet = new Bullet(gameRef, atkDmg, bulletX, bulletY, bulletW, bulletH, targetEnemy, level);
    gameRef->addProjectile(bullet);
}

/**
 * @brief Améliore le canon si possible
 *
 * Consomme la matière nécessaire et met à jour les attributs du bâtiment.
 *
 * @return true si l'amélioration a réussi, false sinon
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
