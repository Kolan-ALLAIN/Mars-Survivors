#include "stun.h"
#include "database/database.h"
#include "game.h"

/**
 * @brief Constructs a Stun effect.
 *
 * Retrieves effect information from the database and initializes the duration.
 *
 * @param game Pointer to the Game instance.
 * @param level Level of the stun effect.
 */
Stun::Stun(Game* game, int level)
    : Effect(game, level)
{
    EffectInfo info = game->getDb()->getEffectInfo("burn", level);
    duration = info.default_duration;
}

/**
 * @brief Destructor for Stun effect.
 */
Stun::~Stun() {}

/**
 * @brief Updates the stun effect's duration.
 *
 * Decreases the remaining duration by the elapsed time.
 * If the duration is less than zero, the effect is considered over.
 *
 * @param dt Time elapsed since last update (in seconds).
 */
void Stun::update(double dt) {
    if (duration < 0) {
        return;
    }
    duration -= dt;
}
