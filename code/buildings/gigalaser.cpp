 #include "gigalaser.h"
#include "game.h"

GigaLaser::GigaLaser(Game* game, int buildX, int buildY, Orientation orient)
    : Weapon(game, GIGALASER, buildX, buildY, orient)
{
    d = new Database();


    BuildingInfo info = d->getBuildingInfo("gigalaser",1);
    if (orient == LEFT || orient == RIGHT)
    {
        w = 80;
        h = 60;
    }
    else
    {
        w = 60;
        h = 80;
    }
    // PENSER à inverser
    //w = (orient == LEFT || orient == RIGHT) ? info.width : info.height;
    //h = (orient == LEFT || orient == RIGHT) ? info.height : info.width;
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
    path = info.path;

    // PENSER A CHANGER AVEC LA BD
    fireDefaultDelay = 1.0;
    fireDelay = 1.0;
    fire = false;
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
    // Return early if the building is broken or disabled
    if (broken || disabled)
    {
        return;
    }

    int laserBeamStartX = 0, laserBeamStartY = 0;
    int beamExtentX = 0, beamExtentY = 0; // The extent of the beam from its start point
    bool enemyInArea = false; // Indicates if at least one enemy is within the laser's range
    int laserRange = 200;

    switch (orientation)
    {
    case UP:
        laserBeamStartX = x     ;
        laserBeamStartY = y - laserRange;
        beamExtentX = 60;
        beamExtentY = laserRange;
        break;
    case RIGHT:
        laserBeamStartX = x + w;
        laserBeamStartY = y ;
        beamExtentX = laserRange;
        beamExtentY = 60;
        break;
    case DOWN:
        laserBeamStartX = x ;
        laserBeamStartY = y + h;
        beamExtentX = 60;
        beamExtentY = laserRange;
        break;
    case LEFT:
        laserBeamStartX = x - laserRange;
        laserBeamStartY = y ;
        beamExtentX = laserRange;
        beamExtentY = 60;
        break;
    }

    QRect laserDetectionRect(laserBeamStartX, laserBeamStartY, beamExtentX, beamExtentY);

    for (auto enemy : *gameRef->getEnemies())
    {
        if (!enemy || enemy->isDead()) continue;

        QRect enemyRect(enemy->getX(), enemy->getY(), enemy->getWidth(), enemy->getHeight());

        if (laserDetectionRect.intersects(enemyRect))
        {
            enemyInArea = true;

            if (fire)
            {
                enemy->receiveDamage(10);
            }
        }
    }
    if (fire)
    {
        fireDelay -= dt;

        if (fireDelay <= 0.0)
        {
            fire = false;
            fireDelay = fireDefaultDelay;
        }

    }
    if(enemyInArea && fire==false)
    {
        atkDelay-=dt;
        if (atkDelay <= 0.0)
        {
            atkDelay=defaultDelay;
            fire=true;

        }
    }
    if (fire)
    {
        gameRef->addLaser(laserDetectionRect, 0.05);
    }


}



bool GigaLaser::upgrade()
{

}

