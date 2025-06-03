#ifndef OBSTACLE_H
#define OBSTACLE_H

#include <QWidget>

// ====================================================================
// à supprimer quand les bullet setont fait et ajoutée le include !!!
// ====================================================================
class Enemy
{
public:
    double getX();
    bool isDead();
};

// !!:

class Obstacle : public QWidget
{
    Q_OBJECT
public:
    explicit Obstacle(QWidget *parent = nullptr, int buildX=-1, int buildY=-1, int width=-1, int height=-1);
    ~Obstacle();
    int getX();
    int getY();
    int getWidth();
    int getHeight();

private:

protected:
    int x;
    int y;
    int w;
    int h;

signals:
};

#endif // OBSTACLE_H
