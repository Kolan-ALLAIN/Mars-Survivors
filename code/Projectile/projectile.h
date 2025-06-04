#ifndef PROJECTILE_H
#define PROJECTILE_H

class Projectile
{
public:
    Projectile();
    int x;
    int y;
    int w;
    int h;
    int dmg;
    int speed;
    bool touched;
};

#endif // PROJECTILE_H
