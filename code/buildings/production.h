#ifndef PRODUCTION_H
#define PRODUCTION_H

#include "building.h"

class Production: public Building {
    protected:
        int matterStock = 0;
        int energyProd = 0;
        int matterProd = 0;

    public:
        Production(Game* game ,BuildingType type, int buildX,int buildY,int width,int height);
        ~Production();
        int getMatterStock(); // !!! met le matterStock à zéro en même temps !!!
        int getEnergyProduction();
        virtual bool upgrade() = 0;
        virtual void update(double dt) = 0;
};

#endif // PRODUCTION_H
