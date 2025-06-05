#ifndef SOLARPANEL_H
#define SOLARPANEL_H

#include "production.h"

class SolarPanel: public Production {
protected:
    BuildingType getType() override { return type; }

public:
    SolarPanel(Game* game ,BuildingType type, int buildX,int buildY,int width,int height);
    ~SolarPanel();
    bool upgrade();
    void update(double dt);
};

#endif // SOLARPANEL_H
