#ifndef GAME_H
#define GAME_H

#include <QObject>
#include <QTimer>
#include <QElapsedTimer>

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

    signals:
        void playerWon();
        void playerLost();
};

#endif // GAME_H
