#ifndef OBSTACLE_H
#define OBSTACLE_H

#include <QWidget>

class Game; // déclaration anticipée

class Obstacle
{
public:
    explicit Obstacle(Game* game, int buildX, int buildY, int width, int height);
    ~Obstacle();
    int getX();
    int getY();
    int getWidth();
    int getHeight();
    void setGame(Game* g);
    Game* getGame() const;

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
