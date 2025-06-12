#include "cannon.h"
#include "game.h"

Cannon::Cannon(Game* game, int buildX, int buildY, Orientation orient)
    : Weapon(game, CANNON, buildX, buildY,orient)
{
    BuildingInfo info = game->getDb()->getBuildingInfo("cannon", 1);
    path = info.path;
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
    BuildingInfo info2 = game->getDb()->getBuildingInfo("cannon", 2);
    upgradeCost=info2.building_cost;
    level = info.level;
    locateNearestEnemy();
}

const double Building::DEFAULT_CANNON_DELAY = 0.8;
const double Building::DEFAULT_CANNON_ATK_DELAY = 0.8;
const int Building::DEFAULT_CANNON_ATK_ANGLE = 90;
const double Building::DEFAULT_CANNON_ATK_RANGE = 150;
const int Building::DEFAULT_CANNON_FIRING_COST = 1;
const int Building::DEFAULT_CANNON_BUILDING_COST = 50;
const int Building::DEFAULT_CANNON_ENERGY_CONSUMPTION = 3;
const int Building::DEFAULT_CANNON_MAX_HP = 80;
const int Building::DEFAULT_CANNON_HP = 80;
const int Building::DEFAULT_CANNON_UPGRADE_COST = 150;
const int Building::DEFAULT_CANNON_LEVEL = 1;

Cannon::~Cannon() {}

void Cannon::update(double dt) {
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

void Cannon::shoot() {
    if (!targetEnemy || !gameRef)
        return; // Sécurité : pas de cible ou pas de contexte de jeu

    // !!! J'ai mis 10 mais c'est ajustable !!!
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
    Bullet *bullet = new Bullet(gameRef, bulletX, bulletY, bulletW, bulletH, targetEnemy, level);
    gameRef->addProjectile(bullet);
}

bool Cannon::upgrade() {
    if (gameRef->consumeMatter(upgradeCost + getRepairCost()) && level < 4) {
        BuildingInfo info = gameRef->getDb()->getBuildingInfo("cannon", level+1);
        path = info.path;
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
        BuildingInfo info2 = gameRef->getDb()->getBuildingInfo("cannon", level+2);
        upgradeCost = info2.building_cost;
        level = info.level;
        return true;
    }
    return false;
}
