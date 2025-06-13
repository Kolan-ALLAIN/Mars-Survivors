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
        // Static default values for Cannon
        static const double DEFAULT_CANNON_DELAY;
        static const double DEFAULT_CANNON_ATK_DELAY;
        static const int DEFAULT_CANNON_ATK_ANGLE;
        static const double DEFAULT_CANNON_ATK_RANGE;
        static const int DEFAULT_CANNON_FIRING_COST;
        static const int DEFAULT_CANNON_BUILDING_COST;
        static const int DEFAULT_CANNON_ENERGY_CONSUMPTION;
        static const int DEFAULT_CANNON_MAX_HP;
        static const int DEFAULT_CANNON_HP;
        static const int DEFAULT_CANNON_UPGRADE_COST;
        static const int DEFAULT_CANNON_LEVEL;

        // Static default values for Extractor
        static const double DEFAULT_EXTRACTOR_DELAY;
        static const double DEFAULT_EXTRACTOR_ATK_DELAY;
        static const int DEFAULT_EXTRACTOR_MATTER_PROD;
        static const int DEFAULT_EXTRACTOR_ENERGY_CONSUMPTION;
        static const int DEFAULT_EXTRACTOR_HP;
        static const int DEFAULT_EXTRACTOR_MAX_HP;
        static const int DEFAULT_EXTRACTOR_LEVEL;
        static const int DEFAULT_EXTRACTOR_UPGRADE_COST;
        static const int DEFAULT_EXTRACTOR_BUILDING_COST;


        // Static default values for Minigun
        static const double DEFAULT_MINIGUN_DELAY;
        static const double DEFAULT_MINIGUN_ATK_DELAY;
        static const int DEFAULT_MINIGUN_ATK_ANGLE;
        static const double DEFAULT_MINIGUN_ATK_RANGE;
        static const int DEFAULT_MINIGUN_FIRING_COST;
        static const int DEFAULT_MINIGUN_BUILDING_COST;
        static const int DEFAULT_MINIGUN_ENERGY_CONSUMPTION;
        static const int DEFAULT_MINIGUN_MAX_HP;
        static const int DEFAULT_MINIGUN_HP;
        static const int DEFAULT_MINIGUN_UPGRADE_COST;
        static const int DEFAULT_MINIGUN_LEVEL;

        // Static default values for Rocket Launcher
        static const double DEFAULT_ROCKET_LAUNCHER_DELAY;
        static const double DEFAULT_ROCKET_LAUNCHER_ATK_DELAY;
        static const int DEFAULT_ROCKET_LAUNCHER_ATK_ANGLE;
        static const double DEFAULT_ROCKET_LAUNCHER_ATK_RANGE;
        static const int DEFAULT_ROCKET_LAUNCHER_FIRING_COST;
        static const int DEFAULT_ROCKET_LAUNCHER_BUILDING_COST;
        static const int DEFAULT_ROCKET_LAUNCHER_ENERGY_CONSUMPTION;
        static const int DEFAULT_ROCKET_LAUNCHER_MAX_HP;
        static const int DEFAULT_ROCKET_LAUNCHER_HP;
        static const int DEFAULT_ROCKET_LAUNCHER_UPGRADE_COST;
        static const int DEFAULT_ROCKET_LAUNCHER_LEVEL;

        // Static default values for Solar Panel
        static const int DEFAULT_SOLAR_PANEL_HP;
        static const int DEFAULT_SOLAR_PANEL_MAX_HP;
        static const int DEFAULT_SOLAR_PANEL_ENERGY_PROD;
        static const int DEFAULT_SOLAR_PANEL_LEVEL;
        static const int DEFAULT_SOLAR_PANEL_UPGRADE_COST;
        static const int DEFAULT_SOLAR_PANEL_BUILDING_COST;

        // Static default values for Wall
        static const int DEFAULT_WALL_BUILDING_COST;
        static const int DEFAULT_WALL_ENERGY_CONSUMPTION;
        static const int DEFAULT_WALL_MAX_HP;
        static const int DEFAULT_WALL_HP;
        static const int DEFAULT_WALL_UPGRADE_COST;
        static const int DEFAULT_WALL_LEVEL;

        // Static default values for SpadeFloor
        static const int DEFAULT_SPADEFLOOR_MAX_HP;
        static const int DEFAULT_SPADEFLOOR_HP;
        static const int DEFAULT_SPADEFLOOR_UPGRADE_COST;
        static const int DEFAULT_SPADEFLOOR_LEVEL;
        static const int DEFAULT_SPADEFLOOR_DAMAGE;
        static const int DEFAULT_SPADEFLOOR_BUILDING_COST;
        static const double DEFAULT_SPADEFLOOR_ATKDELAY;

        // Static default values SHOCKWAVE
        static const double DEFAULT_SHOCKWAVE_DELAY ;
        static const double DEFAULT_SHOCKWAVE_ATK_DELAY ;
        static const double DEFAULT_SHOCKWAVE_ATK_RANGE ;
        static const int DEFAULT_SHOCKWAVE_ATK_ANGLE ;
        static const int  DEFAULT_SHOCKWAVE_FIRING_COST ;
        static const int  DEFAULT_SHOCKWAVE_BUILDING_COST;
        static const int  DEFAULT_SHOCKWAVE_ENERGY_CONSUMPTION ;
        static const int  DEFAULT_SHOCKWAVE_MAX_HP ;
        static const int  DEFAULT_SHOCKWAVE_HP ;
        static const int  DEFAULT_SHOCKWAVE_UPGRADE_COST ;
        static const int  DEFAULT_SHOCKWAVE_LEVEL;

        //Static default values for Tesla
        static const double DEFAULT_TESLA_DELAY ;
        static const double DEFAULT_TESLA_ATK_DELAY ;
        static const int DEFAULT_TESLA_ATK_ANGLE ;
        static const double DEFAULT_TESLA_ATK_RANGE ;
        static const int DEFAULT_TESLA_FIRING_COST ;
        static const int DEFAULT_TESLA_BUILDING_COST ;
        static const int DEFAULT_TESLA_ENERGY_CONSUMPTION ;
        static const int DEFAULT_TESLA_MAX_HP ;
        static const int DEFAULT_TESLA_HP ;
        static const int DEFAULT_TESLA_UPGRADE_COST ;
        static const int DEFAULT_TESLA_LEVEL ;
};

#endif // BUILDING_H
