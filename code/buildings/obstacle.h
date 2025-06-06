#ifndef OBSTACLE_H
#define OBSTACLE_H

#pragma once

#include <QWidget>
#include <vector>

class Game;

class Obstacle {
protected:
    int x;
    int y;
    int w;
    int h;
    Game* gameRef; // pointeur vers Game
    bool fuseBreak;

public:
    Obstacle(Game* game, int buildX, int buildY, int width, int height);
    virtual ~Obstacle() {}
    int getX();
    int getY();
    int getWidth();
    int getHeight();
    void setGame(Game* g);
    Game* getGame();
    bool getfuseBreak();
};

#endif // OBSTACLE_H
