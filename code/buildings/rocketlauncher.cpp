#include "rocketlauncher.h"
#include "game.h"

RocketLauncher::RocketLauncher(Game* game, int buildX, int buildY, Orientation orient)
    : Weapon(game, ROCKETLAUNCHER, buildX, buildY, 60, 60, orient)
{
    defaultDelay = 2.0;
    atkDelay = 2.0;
    atkAngle = 90;
    atkRange = 350;
    firingCost = 10;
    buildingCost = 250;
    energyConsumption = 17;
    maxHp = 400;
    hp = 400;
    upgradeCost = 500;
    level = 1;

    locateNearestEnemy();
}

RocketLauncher::~RocketLauncher() {}

void RocketLauncher::update(double dt) {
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

void RocketLauncher::shoot()
{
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
    Bullet *bullet = new Bullet(gameRef, bulletX, bulletY, 10, 10, targetEnemy,level);
    gameRef->addProjectile(bullet);
}

bool RocketLauncher::upgrade() {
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
