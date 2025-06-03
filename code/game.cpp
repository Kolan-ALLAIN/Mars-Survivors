#include "game.h"

Game::Game(QObject *parent): QObject{parent} {
    timer = new QTimer(this);
    timer->setInterval(20);

    connect(timer, SIGNAL(timeout()), this, SLOT(gameLoop()));
}

Game::~Game() {
    delete timer;
}

void Game::gameLoop() {
    if (gameFinished) {
        timer->stop();
        return;
    }
    double delta = dtChrono.elapsed() / 1000.0;
    dtChrono.restart();

    waveCountdown -= delta;
    if (waveCountdown <= 0) {
        gameFinished = true;
        emit playerWon();
    }
}

void Game::startGame() {
    gameFinished = false;
    waveCountdown = 5.0;
    dtChrono.start();
    gameChrono.start();
    gameLoop();
    timer->start();
}

int Game::getCurrentMatter() {
    return currentMatter;
}

int Game::getMaxEnergy() {
    return maxEnergy;
}

int Game::getAvailableEnergy() {
    return availableEnergy;
}

double Game::getGameTime() {
    return gameChrono.elapsed() / 1000.0;
}

int Game::getGameScore() {
    return score;
}

void Game::endTimers() {
    timer->stop();
}
