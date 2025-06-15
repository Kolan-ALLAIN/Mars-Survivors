#include "stun.h"
#include "database/database.h"
#include "game.h"

Stun::Stun(Game* game, int level)
: Effect(game, level)
{
    EffectInfo info = game->getDb()->getEffectInfo("burn", level);
    duration = info.default_duration;
}

Stun::~Stun() {}

void Stun::update(double dt) {
    if (duration < 0) {
        return;
    }
    duration -= dt;
}
