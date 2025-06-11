#ifndef EFFECT_H
#define EFFECT_H

class Effect
{
public:
    Effect( double aDuration,int aLevel);
    virtual ~Effect() = default;
    bool getisFinish();
    int getLevel();
    virtual void update(double dt);
private:
    double duration ;
    int level ;
    bool isFinish = false;
};

#endif // EFFECT_H
