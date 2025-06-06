#include "production.h"

Production::Production(Game* game,BuildingType type, int buildX, int buildY, int width, int height)
    : Building(game,type, buildX, buildY, width, height)
{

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

