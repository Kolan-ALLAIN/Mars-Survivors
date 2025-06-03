#include "obstacle.h"

Obstacle::Obstacle(Game* game , int buildX, int buildY, int width, int height )
    :  gameRef(game)
{
    x=buildX;
    y=buildY;
    w=width;
    h=height;
}

void Obstacle::setGame(Game* g)
{
    gameRef = g;
}

Game* Obstacle::getGame() const
{
    return gameRef;
}

Obstacle::~Obstacle()
{

}

int Obstacle::getX()
{
    return x;
}

int Obstacle::getY()
{
    return y;
}

int Obstacle::getHeight()
{
    return h;
}

int Obstacle::getWidth()
{
    return w;
}
