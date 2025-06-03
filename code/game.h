#ifndef GAME_H
#define GAME_H

#include <QObject>
#include <QTimer>
#include <QElapsedTimer>
#include <vector>
#include <cmath>
#include "enemies/enemy.h"

#include "building/cannon.h"
#include "enemies/soldier.h"

#include <vector>

enum BuildingType
{
    Cannon,
    SpadeFloor,
    ShockwaveGrenadeLauncher,
    Flamethrower,
    RocketLauncher,
    GigaLaser,
    Tesla,
    Minigun,
    Rocket,
    Wall,
    SolarPanel,
    Extractor
};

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
        QTimer *timer;
        QElapsedTimer dtChrono;
        QElapsedTimer gameChrono;
        std::vector<Obstacle*> AllObstacles;

    private slots:
        void gameLoop();

    public:
        Game(QObject *parent = nullptr);
        ~Game();
        void startGame();
        int getCurrentMatter();
        int getMaxEnergy();
        int getAvailableEnergy();
        double getGameTime();
        std::vector<Enemy *> getEnemies();
        std::vector<Enemy *> getEnemies(double x, double y, int radius);
        bool build(BuildingType type, int buildX, int buildY, int width, int height);
        bool isLocationAvailable(int x, int y, int width = 1, int height = 1);
        int getGameScore();
        void endTimers();

    signals:
        void playerWon();
        void playerLost();
};

#endif // GAME_H
