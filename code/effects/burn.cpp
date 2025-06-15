#include "burn.h"
#include "database/database.h"
#include "game.h"

Burn::Burn(Game* game,int level): Effect(game,level)
{
    EffectInfo info = game->getDb()->getEffectInfo("burn", level);

    duration = info.default_duration;
    dmg = info.dmg;
    delay = info.delay;
    defaultDelay = delay;

}


Burn::~Burn() {}

int Burn::getDamage() {
    if (inflictDmg) {
        return dmg;
    }
    else {
        return 0;
    }
}

void Burn::update(double dt) {
    if (duration <= 0) {
        return;
    }
    duration -= dt;
    delay -= dt;
    if (delay <= 0) {
        inflictDmg = true;
        delay += defaultDelay;
    }
    else {
        inflictDmg = false;
    }
}
