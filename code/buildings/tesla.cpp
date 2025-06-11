#include "tesla.h"
#include "Effect/slowdown.h"
#include "Effect/stun.h"
#include "game.h"

using namespace std;

Tesla::Tesla(Game* game, int buildX, int buildY, Orientation orient)
: Weapon(game, TESLA, buildX, buildY, 60, 60, orient)
{
    defaultDelay =DEFAULT_TESLA_DELAY;
    atkDelay = DEFAULT_TESLA_ATK_DELAY;
    atkAngle = DEFAULT_TESLA_ATK_ANGLE;
    atkRange = DEFAULT_TESLA_ATK_RANGE;
    firingCost = DEFAULT_TESLA_FIRING_COST;
    buildingCost = DEFAULT_TESLA_BUILDING_COST;
    energyConsumption = DEFAULT_TESLA_ENERGY_CONSUMPTION;
    maxHp = DEFAULT_TESLA_MAX_HP;
    hp = DEFAULT_TESLA_MAX_HP;
    upgradeCost = DEFAULT_TESLA_UPGRADE_COST;
    level = DEFAULT_TESLA_LEVEL;
    atkDmg = 10;

    locateNearestEnemy();
}
const double Building::DEFAULT_TESLA_DELAY = 1;
const double Building::DEFAULT_TESLA_ATK_DELAY = 1;
const int Building::DEFAULT_TESLA_ATK_ANGLE = 360;
const double Building::DEFAULT_TESLA_ATK_RANGE = 130;
const int Building::DEFAULT_TESLA_FIRING_COST = 0;
const int Building::DEFAULT_TESLA_BUILDING_COST = 150;
const int Building::DEFAULT_TESLA_ENERGY_CONSUMPTION = 15;
const int Building::DEFAULT_TESLA_MAX_HP = 70;
const int Building::DEFAULT_TESLA_HP = 70;
const int Building::DEFAULT_TESLA_UPGRADE_COST = 150;
const int Building::DEFAULT_TESLA_LEVEL = 1;

Tesla::~Tesla() {}

void Tesla::update(double dt)
{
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

void Tesla::shoot()
{
    if (!targetEnemy || !gameRef)
        return; // Sécurité : pas de cible ou pas de contexte de jeu

    gameRef->addZap(x,y,targetEnemy->getX(),targetEnemy->getY(),0.5 );

    SlowDown* newSlowDown = new SlowDown(5,this->level);
    targetEnemy->addEffect(newSlowDown);
    random_device rd;
    default_random_engine eng(rd());
    uniform_int_distribution<int> distr(1, 10);

    if (distr(eng)==7)
    {
        Stun* newStun = new Stun(2,this->level);
        targetEnemy->addEffect(newStun);
    }

    targetEnemy->receiveDamage(atkDmg);
}

bool Tesla::upgrade()
{
    if (gameRef->consumeMatter(upgradeCost)) {
        // Coefficient logarithmique décroissant
        double factor = 1.0 + (1.75 / std::log(level + 2));  // log(2) ≈ 0.69 → factor ≈ 3.5 au niveau 1
        atkDmg +=5;
        atkRange+=10;
        int temp = maxHp;
        maxHp += 20;
        hp += maxHp-temp;
        level += 1;
        upgradeCost*=factor;
        return true;
    }
    return false;
}
