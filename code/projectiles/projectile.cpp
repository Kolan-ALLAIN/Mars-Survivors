#include "projectile.h"

Projectile::Projectile(Game* game, double buildX, double buildY, double width, double height)
    : gameRef(game)
{
    x = buildX;
    y = buildY;
    w = width;
    h = height;
}

Game* Projectile::getGame()
{
    return gameRef;
}

int Projectile::getX()
{
    return x;
}

int Projectile::getY()
{
    return y;
}
int Projectile::getWidth()
{
    return y;
}
int Projectile::getHeight()
{
    return y;
}

void Projectile::remove()
{
    touched = true;
}

bool Projectile::hasTouched() {
    return touched;
}
