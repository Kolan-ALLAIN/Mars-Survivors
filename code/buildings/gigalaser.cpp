#include "gigalaser.h"
#include "game.h"

GigaLaser::GigaLaser(Game* game, int buildX, int buildY, Orientation orient)
    : Weapon(game, GIGALASER, buildX, buildY, orient)
{

    BuildingInfo info = game->getDb()->getBuildingInfo("gigalaser", 1);
    w = (orient == LEFT || orient == RIGHT) ? info.height: info.width ;
    h = (orient == LEFT || orient == RIGHT) ? info.width : info.height;
    atkDmg = info.atk_dmg;
    d = new Database();

    defaultDelay = info.atk_delay;
    atkDelay = info.atk_delay;

    atkAngle = 0;
    atkRange = 0 ;

    firingCost = info.atk_cost;
    buildingCost = info.building_cost;
    energyConsumption = info.energy_consumption;
    maxHp = info.hp;
    hp = info.hp;
    BuildingInfo info2 = game->getDb()->getBuildingInfo("gigalaser", 2);
    upgradeCost = info2.building_cost;
    level = info.level;
    path = info.path;

    fireDefaultDelay = 1.0;
    fireDelay = 1.0;
    fire = false;
}

GigaLaser::~GigaLaser() {}

bool GigaLaser::isFiring() {
    return fire;
}

void GigaLaser::setFire(bool state) {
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
                enemy->receiveDamage(atkDmg);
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

bool GigaLaser::upgrade() {
    if (gameRef->consumeMatter(upgradeCost + getRepairCost()) && level < 4)
    {
        BuildingInfo info = gameRef->getDb()->getBuildingInfo("gigalaser", level+1);
        path = info.path;
        atkDmg = info.atk_dmg;
        defaultDelay = info.atk_delay;
        atkDelay = info.atk_delay;
        atkRange = info.atk_range;
        firingCost = info.atk_cost;
        buildingCost = info.building_cost;
        energyConsumption = info.energy_consumption;
        maxHp = info.hp;
        hp = info.hp;
        BuildingInfo info2 = gameRef->getDb()->getBuildingInfo("gigalaser", level+2);
        upgradeCost = info2.building_cost;
        level = info.level;
        return true;
    }
    return false;
}
