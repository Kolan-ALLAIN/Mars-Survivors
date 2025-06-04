#include "solarpanel.h"
#include "game.h"

SolarPanel::SolarPanel(Game* game , int buildX,int buildY,int width,int height)
: Production(game, buildX, buildY, width, height )
{
    // BD

}

SolarPanel::~SolarPanel() {}

void SolarPanel::update(double dt)
{


}

int SolarPanel::upgrade(int matter)
{

}
