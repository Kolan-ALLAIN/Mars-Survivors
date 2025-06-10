#ifndef SOLARPANEL_H
#define SOLARPANEL_H

#include "production.h"

class SolarPanel: public Production {


public:
    public:
        SolarPanel(Game* game, int buildX, int buildY);
        ~SolarPanel();
        bool upgrade();
        void update(double dt);
};

#endif // SOLARPANEL_H
