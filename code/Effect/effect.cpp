#include "effect.h"

Effect::Effect(double aDuration,int aLevel)
{
    duration=aDuration;
    level=aLevel;
}

bool Effect::getisFinish()
{
    return isFinish;
}

void Effect::update(double dt)
{
    if (duration-dt <= 0)
    {
        duration = 0;
        isFinish = true;
    }
    else
    {
        duration -= dt;
    }
}

int Effect::getLevel()
{
    return level;
}
