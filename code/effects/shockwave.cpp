#include "shockwave.h"

Shockwave::Shockwave(int level, double time, int x, int y)
: Effect(level, time)
{
    xSpeed = x;
    ySpeed = y;
}

Shockwave::~Shockwave() {}

int Shockwave::getSpeedX()
{
    return xSpeed;
}

int Shockwave::getSpeedY()
{
    return ySpeed;
}

void Shockwave::update(double dt)
{
    if (duration <= 0) {
        return;
    }
    duration -= dt;
}
