#ifndef EXTRACTOR_H
#define EXTRACTOR_H

#include "production.h"

class Extractor: public Production {
    private:
        double delay;
        double defaultDelay;

    public:
        Extractor(Game* game, int buildX, int buildY);
        ~Extractor();

        BuildingType getType() override { return EXTRACTOR; }
        bool upgrade() override;
        void update(double dt) override;
};

#endif // EXTRACTOR_H
