#include "flamethrower.h"
#include "game.h"

Flamethrower::Flamethrower(Game* game, int buildX, int buildY, Orientation orient)
    : Weapon(game, FLAMETHROWER, buildX, buildY,orient)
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
 * @brief Flamethrower::update
 *
 * Mets à jour le bâtiment.
 *
 * @param dt La différence de temps écoulée entre la dernière frame et la frame actuelle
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
        }
        else {
            atkDelay -= dt;
        }
    }
}

/**
 * @brief Flamethrower::shoot
 *
 * Inflige des dégâts et applique un effet de brulûre (Burn) sur les ennemis dans une zone donnée.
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

        // Calcul du centre de l'ennemi
        double enemyCenterX = enemy->getX() + enemy->getWidth() / 2.0;
        double enemyCenterY = enemy->getY() + enemy->getHeight() / 2.0;

        // Distance entre impact et ennemi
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
                // Pensée à changer le temp (5)
                Burn* newBurnEffect = new Burn(getGame(),this->level);
                enemy->addEffect(newBurnEffect);
            }

            enemy->receiveDamage(atkDmg);
        }
    }
    if (targetEnemy->isDead()){
        int temp = gameRef->getGameScore();
        temp += 10;
        gameRef->setScore(temp);
    }
    double originX = this->getX() + this->getWidth() / 2.0;
    double originY = this->getY() + this->getHeight() / 2.0;
    gameRef->addFire(originX, originY, impactCenterX, impactCenterY, range);
    gameRef->addExplosion(impactCenterX,impactCenterY, range, QColor(252, 124, 10, 100) );

}

/**
 * @brief Flamethrower::upgrade
 *
 * Améliore le bâtiment et récupère ses nouvelles valeurs.
 *
 * @return Un booléen indiquant si l'amélioration a bien eu lieu
 */
bool Flamethrower::upgrade() {
    if (gameRef->consumeMatter(upgradeCost + getRepairCost()) && level < 4) {
        BuildingInfo info = gameRef->getDb()->getBuildingInfo("flamethrower", level+1);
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
        BuildingInfo info2 = gameRef->getDb()->getBuildingInfo("flamethrower", level+2);
        upgradeCost = info2.building_cost;
        level = info.level;
        return true;
    }
    return false;
}

/**
 * @brief Flamethrower::isFiring
 * @return Un booléen indiquant si le lance-flammes est en train de tirer
 */
bool Flamethrower::isFiring() {
    return fire;
}

/**
 * @brief Flamethrower::setFire
 *
 * Permet d'activer ou de désactiver le tir du bâtiment.
 *
 * @param state Un booléen indiquant si le bâtiment doit tirer ou non.
 */
void Flamethrower::setFire(bool state) {
    fire = state;
}
