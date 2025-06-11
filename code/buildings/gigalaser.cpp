#include "gigalaser.h"
#include "game.h"

GigaLaser::GigaLaser(Game* game, int buildX, int buildY, Orientation orient)
    : Weapon(game, GIGALASER, buildX, buildY,(orient == LEFT || orient == RIGHT) ? 80 : 60,
             (orient == LEFT || orient == RIGHT) ? 60 : 80, orient)
{
    defaultDelay = 3;
    atkDelay = 3;
    atkAngle = 90;
    atkRange = 150;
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
        // Définir la zone en fonction de l’orientation
        switch (orientation)
        {
        case UP:
            addx = 60;
            addy = -200;
            break;
        case RIGHT:
            addx = 200;
            addy = 60;
            break;
        case DOWN:
            addx = 60;
            addy = 200;
            break;
        case LEFT:
            addx = -200;
            addy = 60;
            break;
        }
        int x1 = std::min(x, x + addx);
        int x2 = std::max(x, x + addx);
        int y1 = std::min(y, y + addy);
        int y2 = std::max(y, y + addy);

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
                    enemy->receiveDamage(10); // ou ajuster les dégâts par seconde
                }
            }
        }

        // Si un ennemi est dans la zone, gérer le cycle tir/repos
        if (enemyDetected)
        {
            atkDelay -= dt;

            if (atkDelay <= 0)
            {
                fire = !fire; // alterner tir / repos
                atkDelay = defaultDelay; // recommencer un cycle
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

