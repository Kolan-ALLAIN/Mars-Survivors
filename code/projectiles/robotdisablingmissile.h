#ifndef ROBOTDISABLINGMISSILE_H
#define ROBOTDISABLINGMISSILE_H

#include "projectiles/enemyprojectile.h"
#include <vector>

class Game;
class Building;

class RobotDisablingMissile : public EnemyProjectile {
public:
    RobotDisablingMissile(Game* game, int damage, double buildX, double buildY, double width, double height, Building* itsTarget);
    virtual ~RobotDisablingMissile();
    bool isFinished() const override;
    void update(double dt) override;

private:
    double speed;
    double disableTimer = 0.0;
    bool triggered = false;
    Building* disabledTarget = nullptr;
    bool finished = false;
};

#endif // ROBOTDISABLINGMISSILE_H
