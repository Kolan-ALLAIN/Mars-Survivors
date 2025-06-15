#include "production.h"

/**
 * @brief Constructor for the Production building.
 *
 * Initializes the production values (energy, matter) and matter stock.
 *
 * @param game Pointer to the current game instance.
 * @param type The type of the building.
 * @param buildX The X coordinate where the building is constructed.
 * @param buildY The Y coordinate where the building is constructed.
 */
Production::Production(Game* game, BuildingType type, int buildX, int buildY)
    : Building(game, type, buildX, buildY)
{
    energyProd = 0;
    matterProd = 0;
    matterStock = 0;
}

/**
 * @brief Destructor for the Production building.
 */
Production::~Production() {}

/**
 * @brief Gets the amount of produced matter waiting to be collected.
 *
 * This method returns the current stored matter and resets the stock to zero.
 *
 * @return The quantity of matter available for collection.
 */
int Production::getMatterStock() {
    int temp = matterStock;
    matterStock = 0;
    return temp;
}

/**
 * @brief Gets the building's energy production.
 *
 * Returns zero if the building is broken or disabled.
 *
 * @return The energy production value of the building.
 */
int Production::getEnergyProduction() {
    if (broken || disabled) {
        return 0;
    }
    else {
        return energyProd;
    }
}
