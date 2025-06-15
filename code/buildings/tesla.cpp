#include "tesla.h"
#include "effects/slowdown.h"
#include "effects/stun.h"
#include "game.h"

using namespace std;

/**
 * @brief Constructeur de la classe Tesla.
 *
 * Initialise un bâtiment Tesla avec ses caractéristiques issues de la base de données,
 * et recherche immédiatement le premier ennemi à cibler.
 *
 * @param game Pointeur vers le contexte du jeu.
 * @param buildX Position X du bâtiment.
 * @param buildY Position Y du bâtiment.
 * @param orient Orientation du bâtiment.
 */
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
    upgradeCost = info2.building_cost;
    level = info.level;
    locateNearestEnemy();
}

/**
 * @brief Destructeur.
 */
Tesla::~Tesla() {}

/**
 * @brief Mets à jour le bâtiment Tesla.
 *
 * - Vérifie si la cible est toujours valide (existe et pas morte),
 *   sinon localise une nouvelle cible.
 * - Si le cooldown d'attaque est terminé, et qu'il y a suffisamment de ressources,
 *   tire sur la cible.
 *
 * @param dt Delta temps (temps écoulé depuis la dernière frame).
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
 * @brief Tire sur l'ennemi ciblé.
 *
 * - Crée un effet visuel de décharge électrique (zap).
 * - Inflige des dégâts à l'ennemi.
 * - Applique un effet de ralentissement (SlowDown).
 * - Avec une chance de 1/10, applique aussi un effet d'immobilisation (Stun).
 */
void Tesla::shoot() {
    if (!targetEnemy || !gameRef)
        return;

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
 * @brief Améliore le bâtiment Tesla.
 *
 * - Vérifie si le joueur a assez de ressources pour payer l'amélioration
 *   et le coût de réparation.
 * - Met à jour toutes les propriétés du bâtiment selon le nouveau niveau.
 *
 * @return true si l'amélioration a été effectuée, false sinon.
 */
bool Tesla::upgrade() {
    if (gameRef->consumeMatter(upgradeCost + getRepairCost()) && level < 4) {
        BuildingInfo info = gameRef->getDb()->getBuildingInfo("tesla", level + 1);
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
        BuildingInfo info2 = gameRef->getDb()->getBuildingInfo("tesla", level + 2);
        upgradeCost = info2.building_cost;
        level = info.level;
        return true;
    }
    return false;
}
