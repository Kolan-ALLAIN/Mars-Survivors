#include "spadefloor.h"
#include "game.h"

SpadeFloor::SpadeFloor(Game* game, int buildX, int buildY, Orientation orient)
    : Weapon(game, SPADEFLOOR, buildX, buildY,orient)
{
    BuildingInfo info = game->getDb()->getBuildingInfo("spade_floor",1);
    w = info.width;
    h = info.height;
    atkDmg = info.atk_dmg;
    atkDelay = info.atk_delay;
    defaultDelay=info.atk_delay;
    maxHp = info.hp;
    hp = info.hp;
    level = info.level;
    buildingCost = info.building_cost;
    path = info.path;
    BuildingInfo info2 = game->getDb()->getBuildingInfo("spade_floor",2);
    upgradeCost = info2.building_cost;
}

SpadeFloor::~SpadeFloor() {}

/**
 * @brief SpadeFloor::update
 *
 * Mets à jour le bâtiment et infige des dégâts aux ennemis situés sur lui.
 *
 * @param dt La différence de temps écoulée entre la dernière frame et la frame actuelle
 */
void SpadeFloor::update(double dt) {
    if (!broken && !disabled) {
        atkDelay -= dt;
        if (atkDelay <= 0) {
            std::vector<Enemy*>* allEnemies = gameRef->getEnemies();
            for (Enemy* enemy : *allEnemies) {
                if (enemy && !enemy->isDead()) {
                    double enemyCenterX = enemy->getX() + enemy->getWidth() / 2.0;
                    double enemyCenterY = enemy->getY() + enemy->getHeight() / 2.0;

                    double buildingX = this->getX();
                    double buildingY = this->getY();
                    double buildingW = this->getWidth();
                    double buildingH = this->getHeight();

                    if (enemyCenterX >= buildingX             &&
                        enemyCenterX <= buildingX + buildingW &&
                        enemyCenterY >= buildingY             &&
                        enemyCenterY <= buildingY + buildingH)
                    {
                        enemy->receiveDamage(atkDmg);
                    }
                }
            }
            atkDelay += defaultDelay;
        }
    }
}

/**
 * @brief SpadeFloor::upgrade
 *
 * Améliore le bâtiment et récupère ses nouvelles valeurs.
 *
 * @return Un booléen indiquant si l'amélioration a bien eu lieu
 */
bool SpadeFloor::upgrade() {
    if (gameRef->consumeMatter(upgradeCost + getRepairCost()) && level < 4) {
        BuildingInfo info = gameRef->getDb()->getBuildingInfo("spade_floor", level+1);
        path = info.path;
        defaultDelay = info.atk_delay;
        atkDmg = info.atk_dmg;
        atkDelay = info.atk_delay;
        buildingCost = info.building_cost;
        energyConsumption = info.energy_consumption;
        maxHp = info.hp;
        hp = info.hp;
        BuildingInfo info2 = gameRef->getDb()->getBuildingInfo("spade_floor", level+2);
        upgradeCost = info2.building_cost;
        level = info.level;
        return true;
    }
    return false;

}
