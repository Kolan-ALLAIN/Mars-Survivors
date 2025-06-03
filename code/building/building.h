#ifndef BUILDING_H
#define BUILDING_H

#include <QWidget>

#include "obstacle.h"
#include "enemies/enemies.h"

class Building
    : public Obstacle
{
    Q_OBJECT
public:
    explicit Building(QWidget *parent = nullptr);
     ~Building();
    int getHp();
    int getMaxHp();
    bool isBroken();
    bool isDisabled();
    int getEnergyConsumption();
    int getBuildingCost();
    int getUpgradeCost();
    int getLevel();
    int getRepairCost();


    void repair();
    //
    void changeDisable();
    int destructionResource();

protected:
    int repairCost;
    int hp;
    int maxHp;
    bool itsBroken;
    bool itsDisable;
    int energyConsumption;
    int buildingCost;
    int upgradeCost;
    int level;

signals:
};

#endif // BUILDING_H
