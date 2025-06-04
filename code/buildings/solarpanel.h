#ifndef SOLARPANEL_H
#define SOLARPANEL_H

#include "production.h"

class SolarPanel: public Production {
    public:
        SolarPanel(Game* game , int buildX,int buildY,int width,int height);
        ~SolarPanel();
        bool upgrade();
        void update(double dt);
};

#endif // SOLARPANEL_H
