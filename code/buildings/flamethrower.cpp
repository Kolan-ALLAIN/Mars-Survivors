#include "flamethrower.h"
#include "game.h"

Flamethrower::Flamethrower(Game* game, int buildX, int buildY, Orientation orient)
    : Weapon(game, FLAMETHROWER, buildX, buildY,orient)
{
    d = new Database();

    BuildingInfo info = d->getBuildingInfo("flamethrower",1);
    path = info.path;
    w = info.width;
    h = info.height;
    defaultDelay = info.atk_delay;
    atkDelay = info.atk_delay;
    atkAngle = info.atk_angle;
    atkRange = info.atk_range;
    firingCost = info.atk_cost;
    buildingCost = info.building_cost;
    energyConsumption = info.energy_consumption;
    maxHp = info.hp;
    hp = info.hp;
    BuildingInfo info2 = d->getBuildingInfo("flamethrower",2);
    upgradeCost=info2.building_cost;
    level = info.level;
    locateNearestEnemy();
}

Flamethrower::~Flamethrower()
{
    delete d;
}

void Flamethrower::update(double dt)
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

void Flamethrower::shoot()
{
    if (!targetEnemy || !gameRef)
        return; // Sécurité : pas de cible ou pas de contexte de jeu


}

bool Flamethrower::upgrade()
{
    if (gameRef->consumeMatter(upgradeCost) and level < 3) {

        return true;
    }
    return false;
}
