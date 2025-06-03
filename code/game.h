#ifndef GAME_H
#define GAME_H

#include <QObject>
#include <QTimer>
#include <QElapsedTimer>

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
        QTimer *timer;
        QElapsedTimer dtChrono;
        QElapsedTimer gameChrono;
        std::vector<Obstacle*> AllObstacles;
        std::vector<Enemy*> AllEnemy;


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
        const std::vector<Enemy*>& getEnemies() const {return AllEnemy;}
        bool build(BuildingType type,int buildX,int buildY,int width,int height);
        bool isLocationAvailable( int x,int y, int width = 1,  int height = 1);

    signals:
        void playerWon();
        void playerLost();
};

#endif // GAME_H
