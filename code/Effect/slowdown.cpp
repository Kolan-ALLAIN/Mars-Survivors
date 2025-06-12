#include "slowdown.h"

SlowDown::SlowDown(double aDuration,int aLevel)
: Effect(aDuration,aLevel)
{

}

void SlowDown::update(double dt)
{
    Effect::update(dt);
}

double SlowDown::getSpeedModifier()
{
    return speedModifier;
}
