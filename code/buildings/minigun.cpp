#include "minigun.h"
#include "game.h"

Minigun::Minigun(Game* game, int buildX, int buildY, Orientation orient)
    : Weapon(game, MINIGUN, buildX, buildY, 40, 40, orient)
{
    // choper les infos de la BD !!!
    defaultDelay = DEFAULT_MINIGUN_DELAY;
    atkDelay = DEFAULT_MINIGUN_ATK_DELAY;
    atkAngle = DEFAULT_MINIGUN_ATK_ANGLE;
    atkRange = DEFAULT_MINIGUN_ATK_RANGE;
    firingCost = DEFAULT_MINIGUN_FIRING_COST;
    buildingCost = DEFAULT_MINIGUN_BUILDING_COST;
    energyConsumption = DEFAULT_MINIGUN_ENERGY_CONSUMPTION;
    maxHp = DEFAULT_MINIGUN_MAX_HP;
    hp = DEFAULT_MINIGUN_MAX_HP;
    upgradeCost = DEFAULT_MINIGUN_UPGRADE_COST;
    level = DEFAULT_MINIGUN_LEVEL;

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
