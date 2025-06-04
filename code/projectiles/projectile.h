#ifndef PROJECTILE_H
#define PROJECTILE_H

class Game;
class Enemy;
class Building;

class Projectile
{
protected:
    Game* gameRef = nullptr; // pointeur vers Game

public:
    Projectile(Game* game, double buildX, double buildY, double width, double height);
    ~Projectile();
    double x;
    double y;
    double w;
    double h;
    int dmg;
    double speed;
    Game* getGame();
    int getX();
    int getY();
    virtual void update(double dt) = 0;
    void remove();
    int getWidth();
    int getHeight();


};

#endif // PROJECTILE_H
