#include "spadefloor.h"
#include "game.h"

SpadeFloor::SpadeFloor(Game* game, int buildX, int buildY, Orientation orient)
    : Weapon(game, SPADEFLOOR, buildX, buildY,orient)
{

    d = new Database();

    BuildingInfo info = d->getBuildingInfo("spade_floor",1);
    w = info.width;
    h = info.height;
    atkDmg=info.atk_dmg;
    maxHp=info.hp;
    hp=info.hp;
    level=info.level;
    BuildingInfo info2 = d->getBuildingInfo("spade_floor",2);
    upgradeCost = info2.building_cost;
    buildingCost = info.building_cost;
    atkDelay=info.atk_delay;
    defaultDelay=info.atk_delay;
    path = info.path;
}

const int Building::DEFAULT_SPADEFLOOR_MAX_HP=150;
const int Building::DEFAULT_SPADEFLOOR_HP = 150;
const int Building::DEFAULT_SPADEFLOOR_UPGRADE_COST = 100;
const int Building::DEFAULT_SPADEFLOOR_LEVEL = 1;
const int Building::DEFAULT_SPADEFLOOR_DAMAGE = 25;
const int Building::DEFAULT_SPADEFLOOR_BUILDING_COST = 50;
const double Building::DEFAULT_SPADEFLOOR_ATKDELAY = 0.75;

SpadeFloor::~SpadeFloor() {
    delete d;
}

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

bool SpadeFloor::upgrade()
{
    if (gameRef->consumeMatter(upgradeCost)) {
        // Coefficient logarithmique décroissant
        double factor = 1.0 + (1.75 / std::log(level + 2));  // log(2) ≈ 0.69 → factor ≈ 3.5 au niveau 1
        atkDmg +=10;
        int temp = maxHp;
        maxHp += 25;
        hp += maxHp-temp;
        level += 1;
        upgradeCost*=factor;
        return true;
    }
    return false;

}
