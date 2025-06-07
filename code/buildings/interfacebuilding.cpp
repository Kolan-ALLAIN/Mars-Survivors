#include "interfacebuilding.h"
#include "game.h"

interfaceBuilding::interfaceBuilding()
{

}


void interfaceBuilding::setTarget(Obstacle* newTaget)
{
    target=newTaget;
}

Obstacle* interfaceBuilding::getTarget()
{
    return target;
}

QRect interfaceBuilding::getButtonDestroyRect() const {
    return buttonDestroyRect;
}

QRect interfaceBuilding::getButtonRepairRect() const {
    return buttonRepairRect;
}

QRect interfaceBuilding::getButtonSwitchStatusRect() const {
    return buttonSwitchStatusRect;
}

QRect interfaceBuilding::getButtonUpgradeRect() const {
    return buttonUpgradeRect;
}
void interfaceBuilding::setButtonDestroyRect(const QRect& rect) {
    buttonDestroyRect = rect;
}

void interfaceBuilding::setButtonRepairRect(const QRect& rect) {
    buttonRepairRect = rect;
}

void interfaceBuilding::setButtonSwitchStatusRect(const QRect& rect) {
    buttonSwitchStatusRect = rect;
}

void interfaceBuilding::setButtonUpgradeRect(const QRect& rect) {
    buttonUpgradeRect = rect;
}
