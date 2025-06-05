#ifndef PROJECTILE_H
#define PROJECTILE_H

class Game;

class Projectile {
    protected:
        double x;
        double y;
        double w;
        double h;
        int dmg;
        double speed;
        bool touched = false;
        Game* gameRef = nullptr; // pointeur vers Game

    public:
        Projectile(Game* game, double buildX, double buildY, double width, double height);
        virtual ~Projectile() {}
        Game* getGame();
        int getX();
        int getY();
        int getWidth();
        int getHeight();
        bool hasTouched();
        void remove();
        virtual void update(double dt) = 0;
};

#endif // PROJECTILE_H
