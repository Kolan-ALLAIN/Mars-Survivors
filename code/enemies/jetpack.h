#ifndef JETPACK_H
#define JETPACK_H

#include "enemies/enemy.h"
#include "buildings/building.h"

class JetPack: public Enemy {
    public:
        JetPack(Game *game, int startX, int startY);
        void update(double dt) override;
        void onDeath() override;
        virtual int getScoreValue() override;
        QString getPath();
    private:
        QString path;
};

#endif // JETPACK_H
