#include "slowdown.h"
#include "database/database.h"
#include "game.h"

SlowDown::SlowDown(Game* game, int level)
: Effect(game, level)
{
    EffectInfo info = game->getDb()->getEffectInfo("burn", level);

    duration = info.default_duration;
    speedModifier = info.modifier;
}

SlowDown::~SlowDown() {}

void SlowDown::update(double dt) {
    if (duration < 0) {
        return;
    }
    duration -= dt;
}

double SlowDown::getSpeedModifier() {
    return speedModifier;
}
