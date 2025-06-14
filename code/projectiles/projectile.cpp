#include "projectile.h"

Projectile::Projectile(Game* game, int damage,double buildX, double buildY, double width, double height)
    : gameRef(game)
{
    x = buildX;
    y = buildY;
    w = width;
    h = height;
    dmg=damage;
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
    return w;
}
int Projectile::getHeight()
{
    return h;
}

void Projectile::remove()
{
    touched = true;
}

bool Projectile::hasTouched() {
    return touched;
}
