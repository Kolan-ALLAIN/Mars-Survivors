#include "shockwave.h"
#include "database/database.h"
#include "game.h"

Shockwave::Shockwave(Game* game,int level, int x, int y): Effect(game, level)
{

    EffectInfo info = game->getDb()->getEffectInfo("shockwave", level);

    modifier = info.modifier;
    duration = info.default_duration;

    xSpeed = x ;
    ySpeed = y ;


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

double Shockwave::getModifier()
{
    return modifier;
}
