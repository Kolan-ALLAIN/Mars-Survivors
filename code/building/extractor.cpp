#include "extractor.h"
#include "game.h"

Extractor::Extractor(Game* game , int buildX,int buildY,int width,int height)
: Production(game, buildX, buildY, width, height )
{
    // BD

}

Extractor::~Extractor() {}

void Production::update(double dt)
{

}

int Production::upgrade(int matter)
{

}

