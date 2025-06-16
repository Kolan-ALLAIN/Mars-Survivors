#include "projectile.h"
#include <QDebug>

/**
 * @brief Constructor for the Projectile base class.
 *
 * @param game Pointer to the game instance.
 * @param damage Damage dealt by the projectile.
 * @param buildX Initial X position.
 * @param buildY Initial Y position.
 * @param width Width of the projectile.
 * @param height Height of the projectile.
 */
Projectile::Projectile(Game* game, int damage, double buildX, double buildY, double width, double height)
    : gameRef(game)
{
    x = buildX;
    y = buildY;
    w = width;
    h = height;
    qDebug() << damage;
    dmg = damage;
}

/**
 * @brief Get a pointer to the game instance.
 * @return Pointer to the Game object.
 */
Game* Projectile::getGame()
{
    return gameRef;
}

/**
 * @brief Get the current X position of the projectile.
 * @return X coordinate.
 */
int Projectile::getX()
{
    return x;
}

/**
 * @brief Get the current Y position of the projectile.
 * @return Y coordinate.
 */
int Projectile::getY()
{
    return y;
}

/**
 * @brief Get the width of the projectile.
 * @return Width value.
 */
int Projectile::getWidth()
{
    return w;
}

/**
 * @brief Get the height of the projectile.
 * @return Height value.
 */
int Projectile::getHeight()
{
    return h;
}

/**
 * @brief Mark the projectile as having touched/hit something.
 */
void Projectile::remove()
{
    touched = true;
}

/**
 * @brief Check if the projectile has already touched/hit something.
 * @return true if touched, false otherwise.
 */
bool Projectile::hasTouched()
{
    return touched;
}
