#include "game.h"

Game::Game(QObject *parent): QObject{parent} {
    timer = new QTimer(this);
    timer->setInterval(20);

    connect(timer, SIGNAL(timeout()), this, SLOT(gameLoop()));
}

Game::~Game() {
    delete timer;
    for (std::vector<Enemy *>::iterator it = enemies.begin(); it != enemies.end(); ++it) {
        delete *it;
    }
    for (std::vector<Obstacle *>::iterator it = obstacles.begin(); it != obstacles.end(); ++it) {
        delete *it;
    }
}

void Game::gameLoop() {
    if (gameFinished) {
        endTimers();
        return;
    }
    double delta = dtChrono.elapsed() / 1000.0;
    dtChrono.restart();

    for (std::vector<Enemy *>::iterator it = enemies.begin(); it != enemies.end();) {
        (**it).update(delta);
        if ((**it).isDead()) {
            delete *it;
            it = enemies.erase(it); // erase() retourne le nouvel itérateur
        }
        else {
            ++it; // Avance seulement si pas de suppression
        }
    }
    for (std::vector<Obstacle *>::iterator it = obstacles.begin(); it != obstacles.end();) {
        if (Building *b = dynamic_cast<Building *>(*it)) {
            b->update(delta);
            if (b->isBroken()) {
                delete *it;
                obstacles.erase(it);
            }
            else {
                ++it;
            }
        }
        else {
            ++it;
        }
    }


    // Example: Keep wave countdown for now, but it means player wins quickly if no other logic
    if (!enemies.empty() && waveCountdown > 0) { // Let's assume wave continues if enemies are present
        // Potentially reset waveCountdown or handle waves differently
    } else if (enemies.empty() && waveCountdown <=0) { // No enemies left AND timer ran out
        // This condition might need refinement based on actual win condition
        // For now, if countdown finishes, player wins.
    }


    for (Obstacle* obs : obstacles) {
        Weapon* weapon = dynamic_cast<Weapon*>(obs); // This will now work if Obstacle is polymorphic
        if (weapon) {
            weapon->update(delta); // This will now work and call the appropriate derived class's update
        }
    }



    // for (std::vector<Enemy *>::iterator it = enemies.begin(); it != enemies.end(); ++it) {
    //     (**it).update(delta);
    //     if ((**it).isDead()) {
    //         enemies.erase(it);
    //         delete *it;
    //     }
    // }

    waveCountdown -= delta;
    if (waveCountdown <= 0) {
        gameFinished = true;
        emit playerWon();
    }
}

void Game::startGame() {
    gameFinished = false;
    waveCountdown = 20.0;
    dtChrono.start();
    gameChrono.start();
    gameLoop();
    timer->start();
}

// ajout kox affichage ennemies
void Game::spawnSoldier(int x, int y) {
    Soldier* newSoldier = new Soldier(x, y);
    enemies.push_back(newSoldier);
}
//fina ajout kox affichage ennemies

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

// Added implementation for getObstacles
std::vector<Obstacle *> Game::getObstacles() const {
    return obstacles;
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

bool Game::build(BuildingType type, int buildX, int buildY, int width, int height) {
    Building *newBuilding;
    switch (type) {
    case CANNON:
        newBuilding = new Cannon(this, buildX, buildY, width, height );
        break; /*
    case SpadeFloor:
        newBuilding = new SpadeFloor(nullptr, x, y, width, height, this);
        break;
    case ShockwaveGrenadeLauncher:
        newBuilding = new ShockwaveGrenadeLauncher(nullptr, x, y, width, height, this);
        break;
    case Flamethrower:
        newBuilding = new Flamethrower(nullptr, x, y, width, height, this);
        break;
    case RocketLauncher:
        newBuilding = new RocketLauncher(nullptr, x, y, width, height, this);
        break;
    case GigaLaser:
        newBuilding = new GigaLaser(nullptr, x, y, width, height, this);
        break;
    case Tesla:
        newBuilding = new Tesla(nullptr, x, y, width, height, this);
        break;
    case Minigun:
        newBuilding = new Minigun(nullptr, x, y, width, height, this);
        break;
    case Rocket:
        newBuilding = new Rocket(nullptr, x, y, width, height, this);
        break;
    case Wall:
        newBuilding = new Wall(nullptr, x, y, width, height, this);
        break;
    case SolarPanel:
        newBuilding = new SolarPanel(nullptr, x, y, width, height, this);
        break;
    case Extractor:
        newBuilding = new Extractor(nullptr, x, y, width, height, this);
        break; */
    default:
        return false; // Type inconnu
    }

    if (isLocationAvailable(newBuilding->getX(), newBuilding->getY(), newBuilding->getWidth(), newBuilding->getHeight())) {
        obstacles.push_back(newBuilding);
        return true;
    }
    return false;
}

bool Game::isLocationAvailable(int x, int y, int width, int height) {
    for (int i = x; i < x+width; i++) {
        for (int j = y; j < y+height; j++) {
            if (cases.count({i, j})) {
                return false;
            }
        }
    }
    return true;
}

int Game::getGameScore() {
    return score;
}

void Game::endTimers() {
    timer->stop();
}
