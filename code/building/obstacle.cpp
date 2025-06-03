#include "obstacle.h"

Obstacle::Obstacle(QWidget *parent , int buildX, int buildY, int width, int height)
    : QWidget{parent}
{
    x=buildX;
    y=buildY;
    w=width;
    h=height;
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
