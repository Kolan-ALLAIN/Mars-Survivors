#include "gigalaser.h"
#include "game.h"

GigaLaser::GigaLaser(Game* game, int buildX, int buildY, Orientation orient)
    : Weapon(game, GIGALASER, buildX, buildY, 60, 80, orient)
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
    int addx,addy;
    if (!broken && !disabled)
    {
        //checher pour chaque ennemie si il est dans le rectangle
        for(auto enemy : *gameRef->getEnemies())
        {
            switch(orientation)
            {
            case UP:
                addx = -60;
                addy = -120;

            case RIGHT:
                addx = 200;
                addy = 60;
            case DOWN:
                addx = 60;
                addy = 200;
            case LEFT:
                addx = -120;
                addy = 60;
            }

            if((enemy->getX()<= x or enemy->getX()<= x + addx)
                and (enemy->getY()<= y or enemy->getY()<= y + addy)
                and isfiring())
            {

                atkDelay = defaultDelay;
                enemy->receiveDamage(10);
                atkDelay -= dt;
                if(atkDelay <= 0) {
                    fire = !fire;
                    atkDelay += defaultDelay;
                }
            }
            // else {
            //     atkDelay -= dt;
            // }
        }
    }
}

bool GigaLaser::upgrade()
{

}

