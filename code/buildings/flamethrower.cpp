#include "flamethrower.h"
#include "game.h"

/**
 * @brief Constructs a Flamethrower building.
 *
 * Initializes the flamethrower with parameters from the database.
 *
 * @param game Pointer to the game instance.
 * @param buildX X coordinate of the building.
 * @param buildY Y coordinate of the building.
 * @param orient Orientation of the flamethrower.
 */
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

/**
 * @brief Destructor.
 */
Flamethrower::~Flamethrower() {}

/**
 * @brief Updates the flamethrower.
 *
 * Searches for a target if needed, decreases attack delay,
 * and fires if possible.
 *
 * @param dt Time elapsed since last update (in seconds).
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
 * @brief Fires a stream of flames that damages and applies a burn effect
 * to all enemies within a radius around the target.
 */
void Flamethrower::shoot()
{
    if (!targetEnemy || !gameRef)
        return; // Safety: no target or no game context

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
 * @brief Upgrades the flamethrower.
 *
 * Updates attributes based on the new level if the player has enough resources.
 *
 * @return true if upgrade succeeded, false otherwise.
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
 * @brief Checks whether the flamethrower is currently firing.
 * @return true if firing, false otherwise.
 */
bool Flamethrower::isFiring() {
    return fire;
}

/**
 * @brief Sets the firing state of the flamethrower.
 *
 * @param state true to start firing, false to stop.
 */
void Flamethrower::setFire(bool state) {
    fire = state;
}
