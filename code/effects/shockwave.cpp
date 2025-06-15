#include "shockwave.h"
#include "database/database.h"
#include "game.h"
/**
 * @brief Constructor for Shockwave effect.
 * Initializes the Shockwave with given parameters.
 *
 * @param game Pointer to the Game object.
 * @param level Level of the effect.
 * @param time Duration time of the effect.
 * @param x Initial speed on the X axis.
 * @param y Initial speed on the Y axis.
 */
Shockwave::Shockwave(Game* game,int level, int x, int y): Effect(game, level)
{

    EffectInfo info = game->getDb()->getEffectInfo("shockwave", level);

    modifier = info.modifier;
    duration = info.default_duration;

    xSpeed = x ;
    ySpeed = y ;


}

/**
 * @brief Destructor for Shockwave effect.
 */
Shockwave::~Shockwave() {}

/**
 * @brief Get the speed in X direction.
 *
 * @return Speed on the X axis.
 */
int Shockwave::getSpeedX()
{
    return xSpeed;
}

/**
 * @brief Get the speed in Y direction.
 *
 * @return Speed on the Y axis.
 */
int Shockwave::getSpeedY()
{
    return ySpeed;
}

/**
 * @brief Update the Shockwave effect state over time.
 * Decreases the duration by dt.
 *
 * @param dt Time elapsed since last update.
 */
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
