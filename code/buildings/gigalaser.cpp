#include "gigalaser.h"
#include "game.h"

GigaLaser::GigaLaser(Game* game, int buildX, int buildY, Orientation orient)
    : Weapon(game, GIGALASER, buildX, buildY, orient)
{
    d = new Database();


    BuildingInfo info = d->getBuildingInfo("gigalaser",1);
    w = (orient == LEFT || orient == RIGHT) ? info.width : info.height;
    h = (orient == LEFT || orient == RIGHT) ? info.height : info.width;
    defaultDelay = info.atk_delay;
    atkDelay = info.atk_delay;
    atkAngle = info.atk_angle;
    atkRange = info.atk_range;
    firingCost = info.atk_cost;
    buildingCost = info.building_cost;
    energyConsumption = info.energy_consumption;
    maxHp = info.hp;
    hp = info.hp;
    BuildingInfo info2 = d->getBuildingInfo("gigalaser",2);
    upgradeCost = info2.building_cost;
    level = info.level;
    locateNearestEnemy();
    path = info.path;
}

GigaLaser::~GigaLaser()
{
    delete d;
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

