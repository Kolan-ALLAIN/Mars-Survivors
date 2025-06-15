#include "production.h"

Production::Production(Game* game, BuildingType type, int buildX, int buildY)
    : Building(game, type, buildX, buildY)
{
    energyProd = 0;
    matterProd = 0;
    matterStock = 0;
}

Production::~Production() {}

/**
 * @brief Production::getMatterStock
 * @return La matière produite en attente d'être récupérée
 */
int Production::getMatterStock() {
    int temp = matterStock;
    matterStock = 0;
    return temp;
}

/**
 * @brief Production::getEnergyProduction
 * @return La production d'énergie du bâtiment
 */
int Production::getEnergyProduction() {
    if (broken || disabled) {
        return 0;
    }
    else {
        return energyProd;
    }
}
