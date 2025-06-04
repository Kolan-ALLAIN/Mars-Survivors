#ifndef PRODUCTION_H
#define PRODUCTION_H

#include "building.h"

class Production : public Building
{
public:
    Production(Game* game , int buildX,int buildY,int width,int height);
    ~Production();
    virtual int upgrade(int matter) = 0;
    virtual void update(double dt) = 0;
    int getMatterStock(); // !!! met le matterStock à zéro en même temps !!!
    int getEnergyProduction();
    int matterStock = 0;
    int energyProd = 0;
    int matterProd = 0;

};

#endif // PRODUCTION_H
