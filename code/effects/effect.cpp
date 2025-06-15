#include "effect.h"
#include "game.h"

/**
 * @brief Constructor for the base Effect class.
 * Initializes the effect with a given game context and level.
 *
 * @param g Pointer to the Game object.
 * @param level Level of the effect.
 */
Effect::Effect(Game *g, int level)
{
    lvl = level;
}

/**
 * @brief Checks if the effect duration has ended.
 *
 * @return true if duration is zero or less, false otherwise.
 */
bool Effect::isDurationOver()
{
    return duration <= 0;
}

/**
 * @brief Gets the level of the effect.
 *
 * @return The current level of the effect.
 */
int Effect::getLevel()
{
    return lvl;
}
