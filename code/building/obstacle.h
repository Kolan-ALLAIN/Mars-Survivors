#ifndef OBSTACLE_H
#define OBSTACLE_H

#pragma once

#include <QWidget>
#include <vector>

//#include "game.h"
class Game;

class Obstacle
{
public:
    explicit Obstacle(Game* game, int buildX, int buildY, int width, int height);
    virtual ~Obstacle();
    int getX();
    int getY();
    int getWidth();
    int getHeight();
    void setGame(Game* g);
    Game* getGame() ;


private:

protected:
    int x;
    int y;
    int w;
    int h;
    Game* gameRef = nullptr; // pointeur vers Game

signals:
};

#endif // OBSTACLE_H
