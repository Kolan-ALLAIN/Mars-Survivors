#ifndef INTERFACEBUILDING_H
#define INTERFACEBUILDING_H

#include "obstacle.h"

class Game;

class interfaceBuilding
{
public:
    interfaceBuilding();
    Obstacle * target = nullptr;
    QRect getButtonDestroyRect() const;
    QRect getButtonRepairRect() const;
    QRect getButtonSwitchStatusRect() const;
    QRect getButtonUpgradeRect() const;
    void setButtonDestroyRect(const QRect& rect);
    void setButtonRepairRect(const QRect& rect);
    void setButtonSwitchStatusRect(const QRect& rect);
    void setButtonUpgradeRect(const QRect& rect);

private:
    void setTarget(Obstacle* newTaget);
    Obstacle* getTarget();
    QRect buttonDestroyRect;
    QRect buttonRepairRect;
    QRect buttonSwitchStatusRect;
    QRect buttonUpgradeRect;
};

#endif // INTERFACEBUILDING_H

// 4 carrée de 100*100 avec 10 entre eux donc rect de 120*450
