#include "burn.h"
#include "database/database.h"
#include "game.h"

/**
 * @brief Constructor of Burn effect.
 * Initializes the Burn effect with data from the database based on the level.
 *
 * @param game Pointer to the Game object.
 * @param level Level of the Burn effect.
 */
Burn::Burn(Game* game, int level) : Effect(game, level)
{
    EffectInfo info = game->getDb()->getEffectInfo("burn", level);

    duration = info.default_duration;
    dmg = info.dmg;
    delay = info.delay;
    defaultDelay = delay;
}

/**
 * @brief Destructor of Burn effect.
 */
Burn::~Burn() {}

/**
 * @brief Returns the damage to be inflicted if applicable.
 *
 * @return The damage value if damage should be inflicted, otherwise 0.
 */
int Burn::getDamage() {
    if (inflictDmg) {
        return dmg;
    }
    else {
        return 0;
    }
}

/**
 * @brief Updates the Burn effect status over time.
 * Decreases duration and delay timers. Sets the inflictDmg flag when damage should be applied.
 *
 * @param dt Time elapsed since last update (in seconds).
 */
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
