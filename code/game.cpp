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

    for (std::vector<Enemy *>::iterator it = enemies.begin(); it != enemies.end(); ++it) {
        (**it).update(delta);
        if ((**it).isDead()) {
            enemies.erase(it);
            delete *it;
        }
    }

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

std::vector<Enemy *> Game::getEnemies() {
    return enemies;
}

// À tester psk chuis honnêtement pas convaincu que ça marche
std::vector<Enemy *> Game::getEnemies(double x, double y, int radius) {
    std::vector<Enemy *> res;
    for (Enemy *e: enemies) {
        double dx = e->getX() - x, dy = e->getY() - y;
        if (sqrt(dx * dx + dy * dy) <= radius) {
            res.push_back(e);
        }
    }
    return res;
}
