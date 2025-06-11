#include "gigalaser.h"
#include "game.h"

GigaLaser::GigaLaser(Game* game, int buildX, int buildY, Orientation orient)
    : Weapon(game, GIGALASER, buildX, buildY,(orient == LEFT || orient == RIGHT) ? 80 : 60,
             (orient == LEFT || orient == RIGHT) ? 60 : 80, orient)
{
    defaultDelay = 3;
    atkDelay = 3;
    atkAngle = 90;
    atkRange = 200;
    firingCost = 1;
    buildingCost = 1;
    energyConsumption = 3;
    maxHp = 80;
    hp = 80;
    upgradeCost = 150;
    level = 1;
    locateNearestEnemy();
}


bool GigaLaser::isfiring()
{
    return fire;
}

void GigaLaser::setFire(bool state)
{
    fire = state;
}

void GigaLaser::update(double dt)
{
    int addx = 0, addy = 0;
    bool enemyDetected = false;

    if (!broken && !disabled)
    {
        int targetX = x;
        int targetY = y;
        // Définir la zone en fonction de l’orientation
        switch (orientation)
        {

        case UP:
            addx = 60;
            addy = -atkRange;
            targetY += 10;
            break;
        case RIGHT:
            addx = atkRange;
            addy = 60;
            targetY +=10;
            targetX += 60;
            break;
        case DOWN:
            addx = 60;
            addy = atkRange;
            targetY += 70;
            break;
        case LEFT:
            addx = -atkRange;
            addy = 60;
            targetY += 10;
            break;
        }
        int x1 = std::min(targetX, targetX + addx);
        int x2 = std::max(targetX, targetX + addx);
        int y1 = std::min(targetY, targetY + addy);
        int y2 = std::max(targetY, targetY + addy);

        // Regarder si un ennemi est dans la zone
        for (auto enemy : *gameRef->getEnemies())
        {
            if (enemy->getX() >= x1 && enemy->getX() <= x2 &&
                enemy->getY() >= y1 && enemy->getY() <= y2)
            {
                enemyDetected = true;

                // Si le laser est en train de tirer, infliger des dégâts
                if (fire)
                {
                    enemy->receiveDamage(10);
                }
            }
        }

        // Si un ennemi est dans la zone, gérer tir/repos
        if (enemyDetected)
        {
            atkDelay -= dt;

            if (atkDelay <= 0)
            {
                fire = !fire;
                atkDelay = defaultDelay;
            }
        }
        else
        {
            // Réinitialiser si aucun ennemi n’est là
            fire = false;
            atkDelay = defaultDelay;
        }
    }
}



bool GigaLaser::upgrade()
{

}

