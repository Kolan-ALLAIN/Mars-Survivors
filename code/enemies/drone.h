#ifndef DRONE_H
#define DRONE_H

#include "enemies/enemy.h"
#include "buildings/building.h"

class Drone : public Enemy {
    public:
        Drone(Game *game, int startX, int startY);
        void update(double dt) override;
        virtual void onDeath();
        virtual int getScoreValue() override;
        QString getPath();
    private:
        QString path;
        bool deathHandled = false;
        double range;
};

#endif // DRONE_H
