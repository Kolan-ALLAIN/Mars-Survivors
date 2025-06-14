#include "minigun.h"
#include "game.h"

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

const double Building::DEFAULT_MINIGUN_DELAY = 0.2;
const double Building::DEFAULT_MINIGUN_ATK_DELAY = 0.2;
const int Building::DEFAULT_MINIGUN_ATK_ANGLE = 90;
const double Building::DEFAULT_MINIGUN_ATK_RANGE = 200;
const int Building::DEFAULT_MINIGUN_FIRING_COST = 1;
const int Building::DEFAULT_MINIGUN_BUILDING_COST = 200;
const int Building::DEFAULT_MINIGUN_ENERGY_CONSUMPTION = 12;
const int Building::DEFAULT_MINIGUN_MAX_HP = 150;
const int Building::DEFAULT_MINIGUN_HP = 150;
const int Building::DEFAULT_MINIGUN_UPGRADE_COST = 600;
const int Building::DEFAULT_MINIGUN_LEVEL = 1;

Minigun::~Minigun() {}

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
        }
        else {
            atkDelay -= dt;
        }
    }
}

void Minigun::shoot()
{
    if (!targetEnemy || !gameRef)
        return;
    int bulletW = 5;
    int bulletH = 5;

    int bulletX = x + w / 2 - bulletW / 2; // Par défaut : centre horizontal
    int bulletY = y + h / 2 - bulletH / 2; // Par défaut : centre vertical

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

    // Ajouter au jeu
    Bullet *bullet = new Bullet(gameRef, bulletX, bulletY, 10, 10, targetEnemy,level);
    gameRef->addProjectile(bullet);
}

bool Minigun::upgrade() {
    if (gameRef->consumeMatter(upgradeCost + getRepairCost()) && level < 4) {
        BuildingInfo info = gameRef->getDb()->getBuildingInfo("minigun", level+1);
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
        BuildingInfo info2 = gameRef->getDb()->getBuildingInfo("minigun", level+2);
        upgradeCost = info2.building_cost;
        level = info.level;
        return true;
    }
    return false;
}
