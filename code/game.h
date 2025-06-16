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
#include "buildings/wall.h"
#include "buildings/interfacebuilding.h"
#include "buildings/Minigun.h"
#include "buildings/gigalaser.h"
#include "buildings/shockwavegrenadelauncher.h"
#include "buildings/rocketlauncher.h"
#include "buildings/spadefloor.h"
#include "buildings/tesla.h"
#include "buildings/flamethrower.h"
#include "effects/shockwave.h"
#include "buildings/rock.h"
#include "database/database.h"


const int WAVE_MAX = 50;

struct Explosion {
    double impactCenterX;
    double impactCenterY;
    int radius;
    double duration;
    QColor color;
};

struct Zap {
    double startX;
    double startY;
    double endX;
    double endY;
    double duration;
};

struct Fire {
    double startX;
    double startY;
    double endX;
    double endY;
    int radius;
    double duration;
};

struct Laser {
    QRect rect;
    double duration;
};

class Game: public QObject {
    Q_OBJECT

    private:
        Database *db;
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
        std::vector<Explosion*> explosions;
        std::vector<Zap*> zaps;
        std::vector<Fire*> fires;
        bool paused = false;
        QString lastError;
        std::vector<Laser*> lasers;
        static bool gameFinished;
        bool lastWave=false;
        bool rocketLauch = false;


    public slots:
        void generateObstaclesInChunk(int chunkX, int chunkY);

    private slots:
        void gameLoop();

    public:
        Game(QObject *parent = nullptr);
        ~Game();
        void startGame();
        void startNextWave();
        Database *getDb();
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
        void spawnEnemies(EnemyType type, int x, int y);
        bool isWaveComplete();
        Wave getWave();
        void addExplosion(double impactCenterX,double impactCenterY, int range, QColor color);
        std::vector<Explosion*>& getExplosions();
        void addZap(double startX, double startY, double endX, double endY, double duration = 0.1);
        std::vector<Zap*>& getZaps();
        void addFire(double startX, double startY, double endX, double endY, int radius);
        std::vector<Fire*>& getFires();
        void addLaser(QRect rect, double duration);
        std::vector<Laser*>& getLasers();
        double getWaveCountdown();
        double getDefaultWaveCountdown();
        void setScore(int newScore);
        bool isPaused();
        void setPause(bool value);
        QString getLastError();
        void lauchRocket();
        QSet<QPoint> exploredChunks;
        const int CHUNK_SIZE = 300;


    signals:
        void gameStarted();
        void playerWon();
        void playerLost();
};

#endif // GAME_H
