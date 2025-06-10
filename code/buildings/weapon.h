#ifndef WEAPON_H
#define WEAPON_H

#include <QWidget>
#include <QDebug>
#include "building.h"

enum Orientation {
    UP,
    RIGHT,
    DOWN,
    LEFT
};

class Weapon: public Building {
    protected:
        int atkDmg;
        int firingCost;
        double atkRange;
        double atkDelay;
        int atkAngle;
        double defaultDelay;
        Enemy *targetEnemy = nullptr;
        Orientation orientation = UP;

    public:
        explicit Weapon(Game* game, BuildingType type, int buildX, int buildY, int width, int height, Orientation orientation);
        virtual ~Weapon();
        int getAtkDmg() const;
        int getFiringCost() const;
        double getAtkRange() const;
        double getAtkDelay() const;
        int getAtkAngle() const;
        double getDefaultDelay() const;
        Enemy* getTargetEnemy() const;
        Orientation getOrientation() const;
        void setRange(int range);
        void setTarget(Enemy * enemy);
        bool locateNearestEnemy();
        void rotate();
        virtual void update(double dt) = 0;
        virtual bool upgrade() = 0;
};

#endif // WEAPON_H
