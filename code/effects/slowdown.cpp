#include "slowdown.h"
#include "database/database.h"
#include "game.h"

/**
 * @brief Construct a new SlowDown effect object.
 *
 * @param game Pointer to the game instance.
 * @param level Level of the slowdown effect.
 */
SlowDown::SlowDown(Game* game, int level)
    : Effect(game, level)
{
    // Récupération des informations d'effet spécifiques au slowdown
    EffectInfo info = game->getDb()->getEffectInfo("slowdown", level);

    duration = info.default_duration;
    speedModifier = info.modifier;
}

/**
 * @brief Destroy the SlowDown effect object.
 */
SlowDown::~SlowDown() {}

/**
 * @brief Update the slowdown effect duration.
 *
 * @param dt Time elapsed since last update.
 */
void SlowDown::update(double dt) {
    if (duration < 0) {
        return;
    }
    duration -= dt;
}

/**
 * @brief Get the speed modifier applied by the slowdown.
 *
 * @return The speed modifier as a double.
 */
double SlowDown::getSpeedModifier() {
    return speedModifier;
}
