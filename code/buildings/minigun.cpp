#include "minigun.h"
#include "game.h"

/**
 * @brief Constructeur de la classe Minigun
 *
 * Initialise une tourelle Minigun avec les données du niveau 1 extraites de la base de données.
 *
 * @param game Pointeur vers le jeu
 * @param buildX Coordonnée X de construction
 * @param buildY Coordonnée Y de construction
 * @param orient Orientation de la tourelle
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
 * @brief Destructeur de la classe Minigun
 */
Minigun::~Minigun() {}

/**
 * @brief Met à jour l'état de la tourelle
 *
 * Gère la recherche d’ennemis, la cadence de tir, et l’exécution du tir si les conditions sont remplies.
 *
 * @param dt Temps écoulé depuis la dernière mise à jour (delta time)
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
 * @brief Effectue un tir vers l’ennemi ciblé
 *
 * Crée une instance de Bullet et l’ajoute au jeu, avec une position adaptée à l’orientation de la tourelle.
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
 * @brief Améliore la tourelle vers le niveau suivant
 *
 * Met à jour les statistiques du Minigun en fonction des données du nouveau niveau.
 *
 * @return true si l’amélioration a réussi, false sinon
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
