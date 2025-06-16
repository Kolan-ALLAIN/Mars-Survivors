#ifndef BUILDING_H
#define BUILDING_H

#include <QWidget>
#include "obstacle.h"
#include "enemies/enemy.h"

enum BuildingType {
    CANNON,
    SPADEFLOOR,
    SHOCKWAVEGRENADELAUNCHER,
    FLAMETHROWER,
    ROCKETLAUNCHER,
    GIGALASER,
    TESLA,
    MINIGUN,
    ROCKET,
    WALL,
    SOLAR,
    EXTRACTOR,
    ROCK,
    NONE
};

class Building: public Obstacle {
    protected:
        BuildingType type;
        int hp;
        int maxHp;
        bool broken = false;
        bool disabled = false;
        int energyConsumption = 0;  // Par défaut, à modifier dans les classes filles
        int buildingCost;
        int upgradeCost;
        int level = 1;
        QString path = ":/images/batiments/texturebug.png";

    public:
        Building(Game* game, BuildingType buildType, int buildX, int buildY);
        virtual ~Building() {}
        int getHp();
        int getMaxHp();
        bool isBroken();
        bool isDisabled();
        int getEnergyConsumption();
        int getBuildingCost();
        int getUpgradeCost();
        int getLevel();
        int getRepairCost();
        bool repair();
        void setDisabledState(bool state);
        int getUserDestroyResources();
        BuildingType getType();
        virtual bool upgrade() = 0;
        virtual void update(double dt) = 0;
        void receiveDamage(int amount);
        QString getPath();
        QString getName();
};

#endif // BUILDING_H
