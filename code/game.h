#ifndef GAME_H
#define GAME_H

#pragma once

#include <QObject>
#include <QTimer>
#include <QElapsedTimer>
#include <vector>
#include <map>
#include <cmath>
#include <random>
#include "wave.h"
#include "enemies/enemy.h"
#include "enemies/soldier.h"
#include "buildings/rocket.h"
#include "buildings/cannon.h"
#include "buildings/solarpanel.h"
#include "buildings/extractor.h"
#include "projectiles/bullet.h"
#include "buildings/interfacebuilding.h"


const int WAVE_MAX = 5;

enum EnemyType {
    SCOUT,
    SOLDIER,
    KAMIKAZE,
    SAPPER,
    TANK,
    UFO,
    JETPACK,
    DRONE,
    KRAKEN,
    ROBOT,
    GENERALE
};

class Game: public QObject {
    Q_OBJECT

    private:
        Wave wave;
        int currentMatter = 150;
        int maxEnergy = 0;
        int energyConsumption = 0;
        double waveCountdown = 90.0;
        double defaultWaveCoutdown = 20.;
        int score = 0;
        std::vector<Enemy *> *enemies;
        std::vector<Obstacle *> *obstacles;
        std::vector<Projectile*> *projectiles;
        std::map<std::pair<int, int>, Obstacle *> cases;
        QTimer *timer;
        QElapsedTimer dtChrono;
        QElapsedTimer gameChrono;
        void emptyVectors();
        void disableRandomBuilding();
        interfaceBuilding * theInterfaceBuilding = new interfaceBuilding;


    private slots:
        void gameLoop();

    public:
        Game(QObject *parent = nullptr);
        ~Game();
        void startGame();
        void startNextWave();
        double getGameTime();
        int getGameScore();
        int getAvailableEnergy();
        int getMaxEnergy();
        int getCurrentMatter();
        void reduceMatter(int nb);
        void addMatter(int nb);
        std::vector<Enemy *> *getEnemies();
        std::vector<Enemy *> *getEnemies(double x, double y, int radius);  // Crée un nouveau vector qu'il faudra delete !!!
        Obstacle *getObstacle(int x, int y);
        std::vector<Obstacle *> *getObstacles();
        std::vector<Projectile *> *getProjectiles();
        bool build(BuildingType type, int buildX, int buildY,Orientation orientation = UP);
        bool isLocationAvailable(int x, int y, int width = 1, int height = 1);
        bool isLocationAvailable(Obstacle *obstacle);
        void endTimers();
        bool consumeMatter(int matter);
        void addProjectile(Projectile* projectile);
        void spawnSoldier(int x, int y); // ajout kox
        void spawnEnemies(EnemyType type, int nb);
        bool isWaveComplete();
        Wave getWave();
        interfaceBuilding* getInterfaceBuilding();
        void resetInterfaceBuilding();
        double getWaveCountdown();
        double getDefaultWaveCountdown();
        void setScore(int newScore);
        static bool gameFinished;

    signals:
        void gameStarted();
        void playerWon();
        void playerLost();
};

#endif // GAME_H
