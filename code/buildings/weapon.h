#ifndef WEAPON_H
#define WEAPON_H

#include <QWidget>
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
        double defaultDelay;
        Enemy *targetEnemy;
        Orientation orientation = DOWN;
        BuildingType getType() override { return type; }


    public:
        explicit Weapon( Game* game ,BuildingType type, int buildX,int buildY,int width,int height);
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
        virtual void update(double dt) = 0;
        virtual bool upgrade() = 0;
        void setRange(int range);
};

#endif // WEAPON_H
