#include "flamethrower.h"
#include "game.h"

Flamethrower::Flamethrower(Game* game, int buildX, int buildY, Orientation orient)
    : Weapon(game, FLAMETHROWER, buildX, buildY, orient)
{
    BuildingInfo info = game->getDb()->getBuildingInfo("flamethrower", 1);
    w = info.width;
    h = info.height;
    atkDmg = info.atk_dmg;
    atkRadius = info.atk_radius;
    defaultDelay = info.atk_delay;
    atkDelay = info.atk_delay;
    atkAngle = info.atk_angle;
    atkRange = info.atk_range;
    firingCost = info.atk_cost;
    buildingCost = info.building_cost;
    energyConsumption = info.energy_consumption;
    maxHp = info.hp;
    hp = info.hp;
    BuildingInfo info2 = game->getDb()->getBuildingInfo("flamethrower", 2);
    upgradeCost = info2.building_cost;
    level = info.level;
    path = info.path;

    locateNearestEnemy();
}

Flamethrower::~Flamethrower() {}

/**
 * @brief Met à jour le lance-flammes.
 *
 * Cherche une cible si nécessaire, réduit le délai d'attaque,
 * et déclenche un tir si possible.
 *
 * @param dt Temps écoulé depuis la dernière mise à jour (en secondes).
 */
void Flamethrower::update(double dt) {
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
 * @brief Tire un jet de flammes qui inflige des dégâts et applique un effet de brûlure
 * à tous les ennemis dans un rayon donné autour de la cible.
 */
void Flamethrower::shoot()
{
    if (!targetEnemy || !gameRef)
        return; // Sécurité : pas de cible ou pas de contexte de jeu

    double range = 25.0;

    double impactCenterX = targetEnemy->getX() + targetEnemy->getWidth() / 2.0;
    double impactCenterY = targetEnemy->getY() + targetEnemy->getHeight() / 2.0;
    std::vector<Enemy*>* allEnemies = gameRef->getEnemies();
    for (Enemy* enemy : *allEnemies)
    {
        if (!enemy || enemy->isDead())
            continue;

        double enemyCenterX = enemy->getX() + enemy->getWidth() / 2.0;
        double enemyCenterY = enemy->getY() + enemy->getHeight() / 2.0;

        double dxImpact = enemyCenterX - impactCenterX;
        double dyImpact = enemyCenterY - impactCenterY;
        double distanceImpact = std::sqrt(dxImpact * dxImpact + dyImpact * dyImpact);

        if (distanceImpact <= range)
        {
            bool alreadyBurning = false;
            std::vector<Effect*> enemyEffects = enemy->getEffects();
            for (Effect* effect : enemyEffects) {
                if (dynamic_cast<Burn*>(effect)) {
                    alreadyBurning = true;
                    break;
                }
            }

            if (!alreadyBurning)
            {
                Burn* newBurnEffect = new Burn(getGame(), this->level);
                enemy->addEffect(newBurnEffect);
            }

            enemy->receiveDamage(atkDmg);
        }
    }

    if (targetEnemy->isDead()) {
        int temp = gameRef->getGameScore();
        temp += 10;
        gameRef->setScore(temp);
    }

    double originX = this->getX() + this->getWidth() / 2.0;
    double originY = this->getY() + this->getHeight() / 2.0;
    gameRef->addFire(originX, originY, impactCenterX, impactCenterY, range);
    gameRef->addExplosion(impactCenterX, impactCenterY, range, QColor(252, 124, 10, 100));
}

/**
 * @brief Améliore le lance-flammes.
 *
 * Met à jour les caractéristiques en fonction du nouveau niveau
 * si le joueur dispose des ressources nécessaires.
 *
 * @return true si l'amélioration a réussi, false sinon.
 */
bool Flamethrower::upgrade() {
    if (gameRef->consumeMatter(upgradeCost + getRepairCost()) && level < 4) {
        BuildingInfo info = gameRef->getDb()->getBuildingInfo("flamethrower", level + 1);
        path = info.path;
        atkDmg = info.atk_dmg;
        atkRadius = info.atk_radius;
        defaultDelay = info.atk_delay;
        atkDelay = info.atk_delay;
        atkAngle = info.atk_angle;
        atkRange = info.atk_range;
        firingCost = info.atk_cost;
        buildingCost = info.building_cost;
        energyConsumption = info.energy_consumption;
        maxHp = info.hp;
        hp = info.hp;
        BuildingInfo info2 = gameRef->getDb()->getBuildingInfo("flamethrower", level + 2);
        upgradeCost = info2.building_cost;
        level = info.level;
        return true;
    }
    return false;
}

/**
 * @brief Indique si le lance-flammes est en train de tirer.
 * @return true si en train de tirer, false sinon.
 */
bool Flamethrower::isFiring() {
    return fire;
}

/**
 * @brief Définit l'état de tir du lance-flammes.
 *
 * @param state true pour activer le tir, false pour l'arrêter.
 */
void Flamethrower::setFire(bool state) {
    fire = state;
}
