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

const int Building::DEFAULT_SPADEFLOOR_MAX_HP=150;
const int Building::DEFAULT_SPADEFLOOR_HP = 150;
const int Building::DEFAULT_SPADEFLOOR_UPGRADE_COST = 100;
const int Building::DEFAULT_SPADEFLOOR_LEVEL = 1;
const int Building::DEFAULT_SPADEFLOOR_DAMAGE = 3;
const int Building::DEFAULT_SPADEFLOOR_BUILDING_COST = 50;
const double Building::DEFAULT_SPADEFLOOR_ATKDELAY = 0.1;

SpadeFloor::~SpadeFloor() {}

void SpadeFloor::update(double dt)
{
    if (!broken && !disabled)
    {
        if (atkDelay - dt <= 0)
        {
            std::vector<Enemy*>* allEnemies = gameRef->getEnemies();
            if (!allEnemies->empty())
            {
                for (Enemy* enemy : *allEnemies)
                {
                    if (enemy && !enemy->isDead())
                    {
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
            }

            atkDelay = defaultDelay;
        }
        else
        {
            atkDelay -= dt;
        }
    }
}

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
