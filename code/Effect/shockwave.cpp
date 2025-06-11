#include "shockwave.h"

Shockwave::Shockwave(double aDuration,int aLevel,int x, int y)
: Effect(aDuration,aLevel)
{
    xSpeed = x;
    ySpeed = y;
}

int Shockwave::getSpeedX()
{
    return xSpeed;
}

int Shockwave::getSpeedY()
{
    return ySpeed;
}
