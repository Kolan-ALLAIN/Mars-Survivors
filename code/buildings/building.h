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
    EXTRACTOR
};

class Building: public Obstacle {
    protected:
        BuildingType type;
        int repairCost;
        int hp;
        int maxHp;
        bool broken = false;
        bool disabled = false;
        int energyConsumption = 0;  // Par défaut, à modifier dans les classes filles
        int buildingCost;
        int upgradeCost;
        int level;

    public:
        Building(Game* game, BuildingType buildType, int buildX, int buildY, int width, int height);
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
        virtual BuildingType getType() = 0;
        virtual bool upgrade() = 0;
        virtual void update(double dt) = 0;
        void receiveDamage(int amount);
};

#endif // BUILDING_H
