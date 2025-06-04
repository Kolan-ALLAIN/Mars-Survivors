#ifndef PRODUCTION_H
#define PRODUCTION_H

#include "building.h"

class Production : public Building
{
public:
    Production(Game* game , int buildX,int buildY,int width,int height);
    ~Production();
    int energyProd;
    int matterProd;
    virtual void update(double dt) = 0;
    virtual int upgrade(int matter) = 0;
};

#endif // PRODUCTION_H
