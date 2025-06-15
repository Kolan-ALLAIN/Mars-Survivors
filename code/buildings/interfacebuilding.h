#ifndef INTERFACEBUILDING_H
#define INTERFACEBUILDING_H

#include "buildings/building.h"
#include <vector>

class Game;

class interfaceBuilding
{
public:
    interfaceBuilding();
    Building *target = nullptr;
    QRect getButtonDestroyRect() const;
    QRect getButtonRepairRect() const;
    QRect getButtonSwitchStatusRect() const;
    QRect getButtonUpgradeRect() const;
    QRect getButtonLauncheRect() const;
    void setButtonLauncheRect(const QRect& rect);
    void setButtonDestroyRect(const QRect& rect);
    void setButtonRepairRect(const QRect& rect);
    void setButtonSwitchStatusRect(const QRect& rect);
    void setButtonUpgradeRect(const QRect& rect);
    QString getText(int index);
    int getMousePointRect();
    void setMousePointRect(int aRect);


private:
    void setTarget(Building* newTaget);
    Building* getTarget();
    QRect buttonDestroyRect;
    QRect buttonRepairRect;
    QRect buttonSwitchStatusRect;
    QRect buttonUpgradeRect;
    QRect buttonLauncheRect;
    std::vector<QString> text;
    int mousePointRect = -1;
};

#endif // INTERFACEBUILDING_H

// 4 carrée de 100*100 avec 10 entre eux donc rect de 120*450
