#ifndef EFFECT_H
#define EFFECT_H

class Effect {
    private:
        double duration;
        int level;

    public:
        Effect(double aDuration,int aLevel);
        virtual ~Effect() = default;
        bool isDurationOver();
        int getLevel();
        virtual void update(double dt);
};

#endif // EFFECT_H
