#ifndef EFFECT_H
#define EFFECT_H

class Game;

class Effect {
    protected:
        double duration;
        int lvl;
        Game* game;

    public:
        Effect(Game* g,int aLevel);
        virtual ~Effect() {}
        bool isDurationOver();
        int getLevel();
        virtual void update(double dt) = 0;
};

#endif // EFFECT_H
