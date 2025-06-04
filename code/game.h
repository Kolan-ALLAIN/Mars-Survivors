#ifndef GAME_H
#define GAME_H

#pragma once

#include <QObject>
#include <QTimer>
#include <QElapsedTimer>
#include <vector>
#include <map>
#include <cmath>
#include "enemies/enemy.h"
#include "enemies/soldier.h"
#include "building/cannon.h"
#include "building/solarpanel.h"
#include "building/extractor.h"
#include "Projectile/bullet.h"

class Game: public QObject {
    Q_OBJECT

    private:
        bool gameFinished = true;
        int currentMatter;
        int maxEnergy;
        int availableEnergy;
        double waveCountdown = 5.0;
        std::vector<Enemy *> enemies;
        int score = 0 ;
        std::vector<Obstacle *> obstacles;
        std::vector<Projectile*> projectiles;
        std::map<std::pair<int, int>, Obstacle *> cases;
        QTimer *timer;
        QElapsedTimer dtChrono;
        QElapsedTimer gameChrono;

    private slots:
        void gameLoop();

    public:
        Game(QObject *parent = nullptr);
        ~Game();
        void startGame();
        int getCurrentMatter();
        void reduceMatter(int nb);
        int getMaxEnergy();
        int getAvailableEnergy();
        double getGameTime();
        std::vector<Enemy *> getEnemies();
        std::vector<Enemy *> getEnemies(double x, double y, int radius);
        bool build(BuildingType type, int buildX, int buildY, int width, int height);
        bool isLocationAvailable(int x, int y, int width = 1, int height = 1);
        int getGameScore();
        void endTimers();
        void addProjectile(Projectile* aProkectile);

    signals:
        void playerWon();
        void playerLost();
};

#endif // GAME_H
