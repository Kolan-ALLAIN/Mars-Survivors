#include "cannon.h"
#include "game.h"

Cannon::Cannon(Game* game, int buildX, int buildY, Orientation orient)
    : Weapon(game, CANNON, buildX, buildY, 40, 40, orient)
{
    // choper les infos de la BD !!!
    defaultDelay = 0.8;
    atkDelay = 0.8;
    atkAngle = 90;
    atkRange = 150;
    firingCost = 1;
    buildingCost = 50;
    energyConsumption = 3;
    maxHp = 80;
    hp = 80;
    upgradeCost = 150;
    level = 1;

    locateNearestEnemy();
}

Cannon::~Cannon() {}

void Cannon::update(double dt)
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

void Cannon::shoot()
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

bool Cannon::upgrade()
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
