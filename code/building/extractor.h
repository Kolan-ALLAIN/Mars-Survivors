#ifndef EXTRACTOR_H
#define EXTRACTOR_H

#include "production.h"

class Extractor : public Production
{
public:
    Extractor(Game* game , int buildX,int buildY,int width,int height);
    ~Extractor();
    int upgrade(int matter);
    void update(double dt);

};

#endif // EXTRACTOR_H
