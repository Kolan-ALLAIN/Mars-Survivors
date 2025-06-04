#include "projectile.h"

Projectile::Projectile(Game* game, double buildX, double buildY, double width, double height)
    :  gameRef(game)
{
    x=buildX;
    y=buildY;
    w=width;
    h=height;
}

Projectile::~Projectile() {}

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

void Projectile::remove()
{

}
