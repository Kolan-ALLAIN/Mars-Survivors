#include "game.h"
#include "buildings/rocket.h"

Game::Game(QObject *parent): QObject{parent} {
    timer = new QTimer(this);
    timer->setInterval(20);

    enemies = new std::vector<Enemy *>;
    obstacles = new std::vector<Obstacle *>;
    projectiles = new std::vector<Projectile *>;

    connect(timer, SIGNAL(timeout()), this, SLOT(gameLoop()));
}

Game::~Game() {
    delete timer;
    for (std::vector<Enemy *>::iterator it = enemies->begin(); it != enemies->end(); ++it) {
        delete *it;
    }
    delete enemies;
    for (std::vector<Obstacle *>::iterator it = obstacles->begin(); it != obstacles->end(); ++it) {
        delete *it;
    }

    delete obstacles;
    for (std::vector<Projectile *>::iterator it = projectiles->begin(); it != projectiles->end(); ++it) {
        delete *it;
    }
    delete projectiles;
}

void Game::gameLoop() {
    if (gameFinished) {
        endTimers();
        return;
    }
    double delta = dtChrono.elapsed() / 1000.0;
    dtChrono.restart();

    energyConsumption = 0;
    maxEnergy = 0;

    for (std::vector<Enemy *>::iterator it = enemies->begin(); it != enemies->end();) {
        (**it).update(delta);
        if ((**it).isDead()) {
            delete *it;
            it = enemies->erase(it);
        }
        else {
            ++it;
        }
    }

    for (std::vector<Obstacle *>::iterator it = obstacles->begin(); it != obstacles->end();) {
        if (Building *b = dynamic_cast<Building *>(*it)) {
            b->update(delta);
            energyConsumption += b->getEnergyConsumption();
            if (Production *prod = dynamic_cast<Production *>(b)) {
                maxEnergy += prod->getEnergyProduction();
                currentMatter += prod->getMatterStock(); // CORRECTION : += au lieu de =
            }
            if (b->isBroken()) {
                // CORRECTION : Nettoyer cases quand un bâtiment est détruit
                for (int i = b->getX(); i < b->getX() + b->getWidth(); i++) {
                    for (int j = b->getY(); j < b->getY() + b->getHeight(); j++) {
                        cases.erase({i, j});
                    }
                }
                delete *it;
                it = obstacles->erase(it);
            }
            else {
                ++it;
            }
        }
        else {
            ++it;
        }
    }

    // Mise à jour des armes
    for (Obstacle* obs : *obstacles) {
        Weapon* weapon = dynamic_cast<Weapon*>(obs);
        if (weapon) {
            weapon->update(delta);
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
    waveCountdown = 20.0;
    dtChrono.start();
    gameChrono.start();
    timer->start();
}

// ajout kox affichage ennemies
void Game::spawnSoldier(int x, int y) {
    Soldier* newSoldier = new Soldier(x, y);
    enemies->push_back(newSoldier);
}
//fin ajout kox affichage ennemies

int Game::getCurrentMatter() {
    return currentMatter;
}

int Game::getMaxEnergy() {
    return maxEnergy;
}

int Game::getAvailableEnergy() {
    return maxEnergy - energyConsumption;
}

double Game::getGameTime() {
    return gameChrono.elapsed() / 1000.0;
}

std::vector<Enemy *> *Game::getEnemies() {
    return enemies;
}

std::vector<Projectile*> *Game::getProjectile() {
    return projectiles;
}

// À tester psk chuis honnêtement pas convaincu que ça marche
std::vector<Enemy *> *Game::getEnemies(double x, double y, int radius) {
    std::vector<Enemy *> *res = new std::vector<Enemy *>;
    for (Enemy *e: *enemies) {
        double dx = e->getX() - x, dy = e->getY() - y;
        if (sqrt(dx * dx + dy * dy) <= radius) {
            res->push_back(e);
        }
    }
    return res;
}

Obstacle *Game::getObstacle(int x, int y) {
    if (cases.find({x, y}) != cases.end()) {
        return cases.at({x, y});
    }
    else {
        return nullptr;
    }
}

std::vector<Obstacle *> *Game::getObstacles() {
    return obstacles;
}

bool Game::build(BuildingType type, int buildX, int buildY, int width, int height) {
    Building *newBuilding = nullptr;

    switch (type) {
    case CANNON:
        newBuilding = new Cannon(this, buildX, buildY, width, height);
        break;
    case SOLAR:
        newBuilding = new SolarPanel(this, buildX, buildY, width, height);
        break;
    case EXTRACTOR:
        newBuilding = new Extractor(this, buildX, buildY, width, height);
<<<<<<< HEAD
        break; /*
    case SPADEFLOOR:
        newBuilding = new SpadeFloor(nullptr, x, y, width, height, this);
        break;
    case SHOCKWAVEGRENADELAUNCHER:
        newBuilding = new ShockwaveGrenadeLauncher(nullptr, x, y, width, height, this);
        break;
    case FLAMETHROWER:
        newBuilding = new Flamethrower(nullptr, x, y, width, height, this);
        break;
    case ROCKETLAUNCHER:
        newBuilding = new RocketLauncher(nullptr, x, y, width, height, this);
        break;
    case GIGALASER:
        newBuilding = new GigaLaser(nullptr, x, y, width, height, this);
        break;
    case TESLA:
        newBuilding = new Tesla(nullptr, x, y, width, height, this);
        break;
    case MINIGUN:
        newBuilding = new Minigun(nullptr, x, y, width, height, this);
        break; */
    case ROCKET:
        newBuilding = new Rocket(this, buildX, buildY, width, height);
        break; /*
    case WALL:
        newBuilding = new Wall(nullptr, x, y, width, height, this);
        break; */
=======
        break;
    case ROCKET:
        newBuilding = new Rocket(this, buildX, buildY, width, height);
        break;
>>>>>>> simon
    default:
        return false; // Type inconnu
    }

<<<<<<< HEAD
    if (isLocationAvailable(buildX, buildY, width, height)) {
        obstacles->push_back(newBuilding);
        for (int i = buildX; i < buildX + width; i++) {
            for (int j = buildY; j < buildY + height; j++) {
                cases.insert({{i, j}, newBuilding});
            }
        }
        return true;
    }
    else {
        delete newBuilding;
        return false;
    }
=======


    obstacles->push_back(newBuilding);
    return true;


    // Vérifier si l'emplacement est disponible
    // if (isLocationAvailable(buildX, buildY, width, height)) {

    //     // Ajouter aux obstacles
    //     obstacles->push_back(newBuilding);
    //     qDebug()<<"nombre de bat : "<< obstacles->size();

    //     for (int i = buildX; i < buildX + width; i++) {
    //         for (int j = buildY; j < buildY + height; j++) {
    //             cases[{i, j}] = newBuilding;
    //         }
    //     }

    //     return true;
    // } else {
    //     delete newBuilding;
    //     return false;
    // }
>>>>>>> simon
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

bool Game::consumeMatter(int matter) {
    if(matter > currentMatter ){
        return false;
    }
    currentMatter -= matter;
    return true;
}


void Game::addProjectile(Projectile* projectile) {
    if (projectile) {
        projectiles->push_back(projectile);
    }
}

double Game::getWaveCountDown() {
    return waveCountdown;
}

bool Game::isWaveComplete() {
    //cherche pour chaque ennemi s'il est mort ou non et renvoie true ou false en fonction de s'il est vivant ou non
    for(Enemy *elt : *enemies) {
        if(!elt->isDead()) {
            return true;
        }
    }
    return false;
}

Wave Game::getWave() {
    return wave;
}
