#ifndef EXTRACTOR_H
#define EXTRACTOR_H

#include "production.h"

class Extractor: public Production {
    private:
        double delay;
        double defaultDelay;
    protected:
        BuildingType getType() override { return type; }

    public:
        Extractor(Game* game,BuildingType type, int buildX, int buildY, int width, int height);
        ~Extractor();
        bool upgrade();
        void update(double dt);
};

#endif // EXTRACTOR_H
