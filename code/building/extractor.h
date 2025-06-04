#ifndef EXTRACTOR_H
#define EXTRACTOR_H

#include "production.h"

class Extractor : public Production
{
public:
    Extractor(Game* game , int buildX,int buildY,int width,int height);
    ~Extractor();
    void update(double dt);
    int upgrade(int matter);
};

#endif // EXTRACTOR_H
