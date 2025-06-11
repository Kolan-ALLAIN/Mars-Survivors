#include "stun.h"

Stun::Stun(double aDuration,int aLevel)
: Effect(aDuration,aLevel)
{

}

void Stun::update(double dt)
{
    Effect::update(dt);
}
