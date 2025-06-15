#include "effect.h"
#include "game.h"

Effect::Effect(Game *g, int level)
{
    lvl = level;
}

bool Effect::isDurationOver()
{
    return duration <= 0;
}

int Effect::getLevel()
{
    return lvl;
}
