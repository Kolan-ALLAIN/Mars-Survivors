#ifndef EFFECT_H
#define EFFECT_H

class Effect {
    protected:
        double duration;
        int lvl;

    public:
        Effect(int aLevel, double aDuration);
        virtual ~Effect() {}
        bool isDurationOver();
        int getLevel();
        virtual void update(double dt) = 0;
};

#endif // EFFECT_H
