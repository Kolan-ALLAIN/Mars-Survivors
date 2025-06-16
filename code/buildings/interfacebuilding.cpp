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

/**
 * @brief interfaceBuilding::getText
 * Returns the text template at the given index.
 * @param index Index of the text element.
 * @return The text string with placeholder, or an empty string if the index is invalid.
 */
QString interfaceBuilding::getText(int index)
{
    if (index >= 0 && index < static_cast<int>(text.size())) {
        return text[index];
    }
    return QString(); // Retourne une chaîne vide si l'index est invalide
}

/**
 * @brief interfaceBuilding::getMousePointRect
 * @return The value of the rectangle used for mouse interaction (selection area).
 */
int interfaceBuilding::getMousePointRect()
{
    return mousePointRect;
}

/**
 * @brief interfaceBuilding::setMousePointRect
 * Sets the mouse interaction rectangle index.
 * @param aRect The new value.
 */
void interfaceBuilding::setMousePointRect(int aRect)
{
    mousePointRect=aRect;
}

/**
 * @brief interfaceBuilding::setTarget
 * Sets the building currently selected by the interface.
 * @param newTaget Pointer to the selected building.
 */
void interfaceBuilding::setTarget(Building* newTaget)
{
    target=newTaget;
}

/**
 * @brief interfaceBuilding::getTarget
 * @return Pointer to the currently selected building.
 */
Building* interfaceBuilding::getTarget()
{
    return target;
}

/**
 * @brief interfaceBuilding::getButtonDestroyRect
 * @return The rectangle area for the "Destroy" button.
 */
QRect interfaceBuilding::getButtonDestroyRect() const {
    return buttonDestroyRect;
}

/**
 * @brief interfaceBuilding::getButtonRepairRect
 * @return The rectangle area for the "Repair" button.
 */
QRect interfaceBuilding::getButtonRepairRect() const {
    return buttonRepairRect;
}

/**
 * @brief interfaceBuilding::getButtonSwitchStatusRect
 * @return The rectangle area for the "Enable/Disable" button.
 */
QRect interfaceBuilding::getButtonSwitchStatusRect() const {
    return buttonSwitchStatusRect;
}

/**
 * @brief interfaceBuilding::getButtonUpgradeRect
 * @return The rectangle area for the "Upgrade" button.
 */
QRect interfaceBuilding::getButtonUpgradeRect() const {
    return buttonUpgradeRect;
}

/**
 * @brief interfaceBuilding::setButtonDestroyRect
 * Sets the rectangle area for the "Destroy" button.
 * @param rect The new rectangle.
 */
void interfaceBuilding::setButtonDestroyRect(const QRect& rect) {
    buttonDestroyRect = rect;
}

/**
 * @brief interfaceBuilding::setButtonRepairRect
 * Sets the rectangle area for the "Repair" button.
 * @param rect The new rectangle.
 */
void interfaceBuilding::setButtonRepairRect(const QRect& rect) {
    buttonRepairRect = rect;
}

/**
 * @brief interfaceBuilding::setButtonSwitchStatusRect
 * Sets the rectangle area for the "Enable/Disable" button.
 * @param rect The new rectangle.
 */
void interfaceBuilding::setButtonSwitchStatusRect(const QRect& rect) {
    buttonSwitchStatusRect = rect;
}


/**
 * @brief interfaceBuilding::setButtonUpgradeRect
 * Sets the rectangle area for the "Upgrade" button.
 * @param rect The new rectangle.
 */
void interfaceBuilding::setButtonUpgradeRect(const QRect& rect) {
    buttonUpgradeRect = rect;
}

/**
 * @brief interfaceBuilding::setButtonLauncheRect
 * Sets the rectangle area for the "Launch" button (e.g. for special weapons).
 * @param rect The new rectangle.
 */
void interfaceBuilding::setButtonLauncheRect(const QRect& rect)
{
    buttonLauncheRect = rect;
}

/**
 * @brief interfaceBuilding::getButtonLauncheRect
 * @return The rectangle area for the "Launch" button.
 */
QRect interfaceBuilding::getButtonLauncheRect() const
{
    return buttonLauncheRect;
}
