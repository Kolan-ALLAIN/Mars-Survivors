#include "tesla.h"
#include "effects/slowdown.h"
#include "effects/stun.h"
#include "game.h"

using namespace std;

Tesla::Tesla(Game* game, int buildX, int buildY, Orientation orient)
: Weapon(game, TESLA, buildX, buildY, orient)
{
    BuildingInfo info = game->getDb()->getBuildingInfo("tesla", 1);
    path = info.path;
    w = info.width;
    h = info.height;
    atkDmg = info.atk_dmg;
    defaultDelay = info.atk_delay;
    atkDelay = info.atk_delay;
    atkAngle = info.atk_angle;
    atkRange = info.atk_range;
    buildingCost = info.building_cost;
    energyConsumption = info.energy_consumption;
    maxHp = info.hp;
    hp = info.hp;
    BuildingInfo info2 = game->getDb()->getBuildingInfo("tesla", 2);
    upgradeCost=info2.building_cost;
    level = info.level;
    locateNearestEnemy();
}

Tesla::~Tesla() {}

/**
 * @brief Tesla::update
 *
 * Mets à jour le bâtiment.
 *
 * @param dt La différence de temps écoulée entre la dernière frame et la frame actuelle
 */
void Tesla::update(double dt) {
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
 * @brief Flamethrower::shoot
 *
 * Inflige des dégâts et applique un effet de ralentissement (SlowDown) sur les ennemis dans une zone donnée.
 * Il y a une chance (1/10) pour que l'ennemi soit immobilisé (Stun) en plus.
 */
void Tesla::shoot() {
    if (!targetEnemy || !gameRef)
        return; // Sécurité : pas de cible ou pas de contexte de jeu

    double startX = getX() + getWidth() / 2.0;
    double startY = getY() + getHeight() / 2.0;

    double endX = targetEnemy->getX() + targetEnemy->getWidth() / 2.0;
    double endY = targetEnemy->getY() + targetEnemy->getHeight() / 2.0;

    gameRef->addZap(startX, startY, endX, endY, 0.5);

    random_device rd;
    default_random_engine eng(rd());
    uniform_int_distribution<int> distr(1, 10);

    SlowDown* newSlowDown = new SlowDown(gameRef, level);
    targetEnemy->addEffect(newSlowDown);
    if (distr(eng) == 7) {
        Stun* newStun = new Stun(gameRef, level);
        targetEnemy->addEffect(newStun);
    }

    targetEnemy->receiveDamage(atkDmg);
}

/**
 * @brief Tesla::upgrade
 *
 * Améliore le bâtiment et récupère ses nouvelles valeurs.
 *
 * @return Un booléen indiquant si l'amélioration a bien eu lieu
 */
bool Tesla::upgrade() {
    if (gameRef->consumeMatter(upgradeCost + getRepairCost()) && level < 4) {
        BuildingInfo info = gameRef->getDb()->getBuildingInfo("tesla", level+1);
        path = info.path;
        atkDmg = info.atk_dmg;
        defaultDelay = info.atk_delay;
        atkDelay = info.atk_delay;
        atkAngle = info.atk_angle;
        firingCost = info.atk_cost;
        buildingCost = info.building_cost;
        energyConsumption = info.energy_consumption;
        maxHp = info.hp;
        hp = info.hp;
        BuildingInfo info2 = gameRef->getDb()->getBuildingInfo("tesla", level+2);
        upgradeCost = info2.building_cost;
        level = info.level;
        return true;
    }
    return false;
}
