#ifndef EXTRACTOR_H
#define EXTRACTOR_H

#include "production.h"

class Extractor: public Production {
    private:
        double delay;
        double defaultDelay;

    public:
        Extractor(Game* game,BuildingType type, int buildX, int buildY, int width, int height);
        ~Extractor();
        bool upgrade();
        void update(double dt);
        BuildingType getType() override { return EXTRACTOR; }

};

#endif // EXTRACTOR_H
