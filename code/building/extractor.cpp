#include "extractor.h"
#include "game.h"

Extractor::Extractor(Game* game , int buildX,int buildY,int width,int height)
: Production(game, buildX, buildY, width, height )
{
    // BD

}

Extractor::~Extractor() {}

void Extractor::update(double dt)
{

}

int Extractor::upgrade(int matter)
{
    // À faire
    return 0;
}

