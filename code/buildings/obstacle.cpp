#include "obstacle.h"

/**
 * @class Obstacle
 * @brief Represents an obstacle in the game.
 *
 * An obstacle has a position (x, y) and dimensions (width, height).
 * It is linked to the game context via a pointer to the Game class.
 */
Obstacle::Obstacle(Game* game , int buildX, int buildY)
    :  gameRef(game)
{
    x = buildX;
    y = buildY;
}

/**
 * @brief Sets the game reference for the obstacle.
 *
 * Allows to modify or initialize the pointer to the current game.
 *
 * @param g A pointer to the current game instance.
 */
void Obstacle::setGame(Game* g) {
    gameRef = g;
}

/**
 * @brief Gets the game pointer to which the obstacle belongs.
 *
 * @return A pointer to the game instance.
 */
Game* Obstacle::getGame() {
    return gameRef;
}

/**
 * @brief Returns the x-coordinate of the obstacle.
 *
 * @return The horizontal position of the obstacle.
 */
int Obstacle::getX() {
    return x;
}

/**
 * @brief Returns the y-coordinate of the obstacle.
 *
 * @return The vertical position of the obstacle.
 */
int Obstacle::getY() {
    return y;
}

/**
 * @brief Returns the height of the obstacle.
 *
 * @return The height in pixels (or game units).
 */
int Obstacle::getHeight() {
    return h;
}

/**
 * @brief Returns the width of the obstacle.
 *
 * @return The width in pixels (or game units).
 */
int Obstacle::getWidth() {
    return w;
}
