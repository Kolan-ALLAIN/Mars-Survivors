#ifndef SHOCKWAVE_H
#define SHOCKWAVE_H

#include "effect.h"

class Shockwave : public Effect
{
public:
    Shockwave(double aDuration,int aLevel, int x, int y);
    ~Shockwave();
    int getSpeedX();
    int getSpeedY();
    void update(double dt) override;
private:
    int xSpeed;
    int ySpeed;
};

#endif // SHOCKWAVE_H
