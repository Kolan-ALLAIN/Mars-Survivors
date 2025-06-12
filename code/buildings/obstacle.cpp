#include "obstacle.h"

Obstacle::Obstacle(Game* game , int buildX, int buildY)
    :  gameRef(game)
{
    x=buildX;
    y=buildY;
}


void Obstacle::setGame(Game* g)
{
    gameRef = g;
}

Game* Obstacle::getGame()
{
    return gameRef;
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
