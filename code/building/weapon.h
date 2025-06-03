#ifndef WEAPON_H
#define WEAPON_H

#include <QWidget>
#include "building.h"

enum Orientation
{
    UP,
    RIGHT,
    DOWN,
    LEFT
};

class Weapon : public Building
{

public:
    explicit Weapon( Game* game , int buildX,int buildY,int width,int height);
    virtual ~Weapon();
    void setTarget(Enemy * enemy);
    void rotate();
    int getAtkDmg() const;
    int getFiringCost() const;
    double getAtkRange() const;
    double getAtkDelay() const;
    double getDefaultDelay() const;
    Enemy* getTargetEnemy() const;
    Orientation getOrientation() const;
    virtual void update(double dt) {
        // Default implementation (can be empty if derived classes handle all logic)
    }

protected:
    int atkDmg;
    int firingCost;
    double atkRange;
    double atkDelay;
    double defaultDelay;
    Enemy * targetEnemy;
    Orientation orientation = DOWN;

signals:
};

#endif // WEAPON_H
