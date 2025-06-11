#ifndef EXTRACTOR_H
#define EXTRACTOR_H

#include "database/database.h"
#include "production.h"

class Extractor: public Production {
    private:
        double delay;
        double defaultDelay;
        Database *d;


    public:
        Extractor(Game* game, int buildX, int buildY);
        ~Extractor();
        bool upgrade() override;
        void update(double dt) override;
};

#endif // EXTRACTOR_H
