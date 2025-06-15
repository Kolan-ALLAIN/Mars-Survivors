#include "interfacebuilding.h"
#include "game.h"

interfaceBuilding::interfaceBuilding()
{

    text.push_back("Resources if sell : %1");
    text.push_back("Repair Cost: %1");
    text.push_back("Energy : %1");
    text.push_back("Upgrade Cost: %1");
    text.push_back("Level: %1");
}

QString interfaceBuilding::getText(int index)
{
    if (index >= 0 && index < static_cast<int>(text.size())) {
        return text[index];
    }
    return QString(); // Retourne une chaîne vide si l'index est invalide
}

int interfaceBuilding::getMousePointRect()
{
    return mousePointRect;
}
void interfaceBuilding::setMousePointRect(int aRect)
{
    mousePointRect=aRect;
}

void interfaceBuilding::setTarget(Building* newTaget)
{
    target=newTaget;
}

Building* interfaceBuilding::getTarget()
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


void interfaceBuilding::setButtonLauncheRect(const QRect& rect)
{
    buttonLauncheRect = rect;
}

QRect interfaceBuilding::getButtonLauncheRect() const
{
    return buttonLauncheRect;
}
