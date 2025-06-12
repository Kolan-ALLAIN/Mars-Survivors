#include "production.h"

Production::Production(Game* game, BuildingType type, int buildX, int buildY)
    : Building(game, type, buildX, buildY)
{
    energyProd = 0;
    matterProd = 0;
    matterStock = 0;
}

Production::~Production() {}

int Production::getMatterStock() {
    int temp = matterStock;
    matterStock = 0;
    return temp;
}

int Production::getEnergyProduction() {
    if (broken || disabled) {
        return 0;
    }
    else {
        return energyProd;
    }
}

