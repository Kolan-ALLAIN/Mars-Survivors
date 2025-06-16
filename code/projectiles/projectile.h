#ifndef PROJECTILE_H
#define PROJECTILE_H

class Game;

class Projectile {
    protected:
        double x = 10;
        double y = 10;
        double w = 10;
        double h = 10;
        int dmg = 1;
        double speed = 10;
        bool touched = false;
        Game* gameRef; // pointeur vers Game
        bool finished = false;

    public:
        Projectile(Game* game,int damage, double buildX, double buildY, double width, double height);
        virtual ~Projectile() {}
        Game* getGame();
        int getX();
        int getY();
        int getWidth();
        int getHeight();
        bool hasTouched();
        void remove();
        virtual void update(double dt) = 0;
        virtual bool isFinished() const { return finished;};
};

#endif // PROJECTILE_H
