#ifndef EFFECT_H
#define EFFECT_H

class Effect
{
public:
    Effect( double aDuration,int aLevel);
    bool getisFinish();
    void update(double dt);
private:
    double duration ;
    int level ;
    bool isFinish = false;
};

#endif // EFFECT_H
