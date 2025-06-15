#include "game.h"
#include "buildings/gigalaser.h"
#include "buildings/rocket.h"
#include "enemies/scout.h"
#include "enemies/kamikaze.h"
#include "enemies/sapper.h"
#include "enemies/tank.h"
#include "enemies/ufo.h"
#include "enemies/jetpack.h"
#include "enemies/drone.h"
#include "enemies/general.h"
#include "enemies/kraken.h"
#include "enemies/robot.h"
#include <QDebug>
#include <QMessageBox>

Game::Game(QObject *parent): QObject{parent} {
    db = new Database;
    timer = new QTimer(this);
    timer->setInterval(20);

    enemies = new std::vector<Enemy *>;
    obstacles = new std::vector<Obstacle *>;
    projectiles = new std::vector<Projectile *>;

    connect(timer, SIGNAL(timeout()), this, SLOT(gameLoop()));

    exploredChunks.insert(QPoint(0 / CHUNK_SIZE, 0 / CHUNK_SIZE));
}

Game::~Game() {
    emptyVectors();
    delete timer;
    delete enemies;
    delete obstacles;
    delete projectiles;
    delete db;
    for (Zap* zap : zaps) {
        delete zap;
    }
    zaps.clear();
    for (Explosion* exp : explosions) {
        delete exp;
    }
    explosions.clear();
    for (Laser* laser : lasers) {
        delete laser;
    }
    lasers.clear();
}

void Game::emptyVectors() {
    std::vector<Enemy *>::iterator it1 = enemies->begin();
    while (it1 != enemies->end()) {
        delete *it1;
        it1 = enemies->erase(it1);
    }
    std::vector<Obstacle *>::iterator it2 = obstacles->begin();
    while (it2 != obstacles->end()) {
        delete *it2;
        it2 = obstacles->erase(it2);
    }
    std::vector<Projectile *>::iterator it3 = projectiles->begin();
    while (it3 != projectiles->end()) {
        delete *it3;
        it3 = projectiles->erase(it3);
    }
    cases.clear();
}

bool Game::gameFinished = false;

void Game::gameLoop() {
    if (gameFinished) {
        qDebug() << "Game fini";
        endTimers();
        return;
    }
    if (paused)
    {
        return;
    }
    double delta = dtChrono.elapsed() / 1000.0;
    dtChrono.restart();

    for (std::vector<Enemy *>::iterator it = enemies->begin(); it != enemies->end(); ++it) {
        if (!(**it).isDead()) {
            (**it).update(delta);
        }
    }
    energyConsumption = 0;
    maxEnergy = 0;
    for (std::vector<Obstacle *>::iterator it = obstacles->begin(); it != obstacles->end(); ++it) {
        if (Building *b = dynamic_cast<Building *>(*it)) {
            if (b->isDisabled() && b->getType()!=ROCKET) {
                continue; // Ignore les bâtiments désactivés
            }
            if (!b->isBroken() ) {
                b->update(delta);
                energyConsumption += b->getEnergyConsumption();
                if (Production *prod = dynamic_cast<Production *>(b)) {
                    maxEnergy += prod->getEnergyProduction();
                    currentMatter += prod->getMatterStock();
                }
            }
            else if (dynamic_cast<Rocket *>(*it)) {
                gameFinished = true;
                emit playerLost();
                return;
            }
        }
    }

    // Mise à jour et nettoyage des projectiles
    for (std::vector<Projectile *>::iterator it = projectiles->begin(); it != projectiles->end();) {
        (**it).update(delta);
        if ((**it).hasTouched() && (**it).isFinished()) {
            delete *it;
            it = projectiles->erase(it);
        }
        else {
            ++it;
        }
    }
    
    if (energyConsumption > maxEnergy) {
        int nbBuildings = 0;
        std::vector<Building *> buildings;
        for (std::vector<Obstacle *>::iterator it = obstacles->begin(); it != obstacles->end(); ++it) {
            if (Building *b = dynamic_cast<Building *>(*it)) {
                Rocket *r = dynamic_cast<Rocket *>(b);
                if (b->getEnergyConsumption() > 0 && !r) {
                    buildings.push_back(b);
                    nbBuildings++;
                }
            }
        }
        std::random_device rd;
        std::default_random_engine eng(rd());
        std::uniform_int_distribution<int> distr(0, buildings.size() - 1);
        while (energyConsumption > maxEnergy && nbBuildings > 0) {
            Building *toDisable = buildings.at(distr(eng));
            energyConsumption -= toDisable->getEnergyConsumption();
            toDisable->setDisabledState(true);
            nbBuildings--;
        }
    }

    Rocket* theRocket = nullptr;
    for (auto it = obstacles->begin(); it != obstacles->end(); ++it) {
        theRocket = dynamic_cast<Rocket*>(*it);
        if (theRocket) {
            break;
        }
    }
    if (theRocket && !lastWave) {
        if (rocketLauch) {
            waveCountdown = 0 ;
            lastWave = true;
            wave.increaseWave();
            wave.increaseWave();
            wave.increaseWave();
            waveCountdown = defaultWaveCoutdown ;
            spawnEnemies(SCOUT, wave.getNumberScout());
            spawnEnemies(SOLDIER, wave.getNumberSoldier());
            spawnEnemies(SAPPER, wave.getNumberSapper());
            spawnEnemies(TANK, wave.getNumberTank());
            spawnEnemies(KAMIKAZE, wave.getNumberKamikaze());
            spawnEnemies(DRONE, wave.getNumberDrone());
            spawnEnemies(UFO, wave.getNumberUFO());
            spawnEnemies(JETPACK, wave.getNumberJetPack());
            spawnEnemies(ROBOT, 1);
        }
    }
    if (!lastWave) {
        waveCountdown -= delta;
    }
    if (wave.getWaveNumber() >= WAVE_MAX) {
        gameFinished = true;
        emit playerWon();
        // if (isWaveComplete()) {
        //     emit playerWon();
        // }
        // else {
        //     emit playerLost();
        // }
        return;
    } 
    else if (waveCountdown <= 0 && !lastWave) {
        wave.increaseWave();
        score += 50;
        if (wave.getWaveNumber() != WAVE_MAX - 1) {
            waveCountdown = defaultWaveCoutdown ;
            spawnEnemies(SCOUT, wave.getNumberScout());
            spawnEnemies(SOLDIER, wave.getNumberSoldier());
            spawnEnemies(SAPPER, wave.getNumberSapper());
            spawnEnemies(TANK, wave.getNumberTank());
            spawnEnemies(KAMIKAZE, wave.getNumberKamikaze());
            spawnEnemies(DRONE, wave.getNumberDrone());
            spawnEnemies(UFO, wave.getNumberUFO());
            spawnEnemies(JETPACK, wave.getNumberJetPack());
            spawnEnemies(KRAKEN, wave.getNumberKraken());
            spawnEnemies(GENERAL, wave.getNumberGeneral());
        }
    }

    bool allEnemiesDead = std::all_of(enemies->begin(), enemies->end(),
                                      [](Enemy* e) { return e->isDead(); });
    if (lastWave && allEnemiesDead) {
        gameFinished = true;
        emit playerWon();
    }
}

void Game::lauchRocket()
{
    rocketLauch=true;
}

void Game::startGame() {
    emptyVectors();
    gameFinished = false;
    waveCountdown = 20.0;
    wave.resetWave();
    currentMatter = 250;
    dtChrono.start();
    gameChrono.start();
    timer->start();
    paused = false;
    emit gameStarted();
}

void Game::startNextWave() {
    std::vector<Enemy *>::iterator it1 = enemies->begin();
    while (it1 != enemies->end()) {
        // Pas besoin de vérifier s'ils sont morts puisque c'est la condition pour que la prochaine vague se lance
        delete *it1;
        it1 = enemies->erase(it1);
    }
    std::vector<Obstacle *>::iterator it2 = obstacles->begin();
    while (it2 != obstacles->end()) {
        if (Building *b = dynamic_cast<Building *>(*it2)) {
            if (b->isBroken()) {
                for (int i = b->getX(); i < b->getX() + b->getWidth(); i++) {
                    for (int j = b->getY(); j < b->getY() + b->getHeight(); j++) {
                        cases.erase({i, j});
                    }
                }
                delete *it2;
                it2 = obstacles->erase(it2);
            }
            else if (Weapon *w = dynamic_cast<Weapon *>(b)) {
                w->setTarget(nullptr);
                ++it2;
            }
        }
        else {
            ++it2;
        }
    }
    std::vector<Projectile *>::iterator it3 = projectiles->begin();
    while (it3 != projectiles->end()) {
        // On supprime tous les projectiles
        delete *it3;
        it3 = projectiles->erase(it3);
    }
}

Database *Game::getDb() {
    return db;
}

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

std::vector<Projectile *> *Game::getProjectiles() {
    return projectiles;
}

// À tester psk chuis honnêtement pas convaincu que ça marche
std::vector<Enemy *> *Game::getEnemies(double x, double y, int radius) {
    std::vector<Enemy *> *res = new std::vector<Enemy *>;
    for (std::vector<Enemy *>::iterator it = enemies->begin(); it != enemies->end(); ++it) {
        double dx = (**it).getX() + (**it).getWidth() - x,
            dy = (**it).getY() + (**it).getHeight() - y;
        if (std::sqrt(dx * dx + dy * dy) <= radius) {
            res->push_back(*it);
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

bool Game::build(BuildingType type, int buildX, int buildY, Orientation orientation) {
    Building *newBuilding = nullptr;
    Rock* newRock = nullptr;

    switch (type) {
    case ROCK:
        newRock = new Rock(this,ROCK,buildX, buildY);
        break;
    case CANNON:
        newBuilding = new Cannon(this, buildX, buildY,orientation);
        break;
    case SOLAR:
        newBuilding = new SolarPanel(this, buildX, buildY);
        break;
    case EXTRACTOR:
        newBuilding = new Extractor(this, buildX, buildY);
        break;
    case WALL:
        newBuilding = new Wall(this, buildX, buildY);
        break;
    case MINIGUN:
        newBuilding = new Minigun(this, buildX, buildY,orientation);
        break;
    case GIGALASER:
        newBuilding = new GigaLaser(this, buildX, buildY,orientation);
        break;

    case ROCKETLAUNCHER:
        newBuilding = new RocketLauncher(this, buildX, buildY,orientation);
        break;
    case SPADEFLOOR:
        newBuilding = new SpadeFloor(this, buildX, buildY,orientation);
        break;
    case SHOCKWAVEGRENADELAUNCHER:
        newBuilding = new ShockwaveGrenadeLauncher(this, buildX, buildY,orientation);
        break;
    case TESLA:
        newBuilding = new Tesla(this, buildX, buildY,orientation);
        break;
    case FLAMETHROWER:
        newBuilding = new Flamethrower(this, buildX, buildY,orientation);
        break;
    case ROCKET:
        for (std::vector<Obstacle *>::iterator it = obstacles->begin(); it != obstacles->end(); ++it) {
            if (dynamic_cast<Rocket *>(*it)) {
                return false;  // Il existe déjà une fusée
            }
        }
        newBuilding = new Rocket(this, buildX, buildY);
        break;
    default:
        return false; // Type inconnu
    }

    if (newBuilding) {
        if (!consumeMatter(newBuilding->getBuildingCost())) {
            lastError = "Vous n'avez pas assez de matière !";
        }
        else if (isLocationAvailable(newBuilding)) {
            obstacles->push_back(newBuilding);
            for (int i = buildX; i < buildX + newBuilding->getWidth(); i++) {
                for (int j = buildY; j < buildY + newBuilding->getHeight(); j++) {
                    cases.insert({{i, j}, newBuilding});
                }
            }
            return true;
        }
        else {
            lastError = "Il y a un bâtiment en dessous !";
        }
    }
    else {
        lastError = "Il y a un bâtiment en dessous et vous n'avez pas assez de matière !";
    }
    if (newRock)
    {
        obstacles->push_back(newRock);
        for (int i = buildX; i < buildX + newRock->getWidth(); i++) {
            for (int j = buildY; j < buildY + newRock->getHeight(); j++) {
                cases.insert({{i, j}, newRock});
            }
        }
    }
    delete newBuilding;
    return false;
}

bool Game::isLocationAvailable(int x, int y, int width, int height) {
    for (int i = x; i < x+width; i++) {
        for (int j = y; j < y+height; j++) {
            if (cases.count({i, j}))
            {
                Obstacle *obs = cases.at({i, j});
                Building *b = dynamic_cast<Building *>(obs);
                if (b != nullptr && !b->isBroken()) {
                    return false;
                }
                Rock *r = dynamic_cast<Rock *>(obs);
                if (r != nullptr) {
                    return false;
                }
            }
        }
    }
    return true;
}

bool Game::isLocationAvailable(Obstacle *obstacle) {
    return isLocationAvailable(obstacle->getX(), obstacle->getY(), obstacle->getWidth(), obstacle->getHeight());
}

int Game::getGameScore() {
    return score;
}

void Game::endTimers() {
    timer->stop();
}

bool Game::consumeMatter(int matter) {
    if (matter > currentMatter){
        return false;
    }
    currentMatter -= matter;
    return true;
}
void Game::addMatter(int nb)
{
    currentMatter+=nb;
}
void Game::addProjectile(Projectile* projectile) {
    if (projectile) {
        projectiles->push_back(projectile);
    }
}


bool Game::isWaveComplete() {
    //cherche pour chaque ennemi s'il est mort ou non et renvoie true ou false en fonction de s'il est vivant ou non
    for (Enemy *elt: *enemies) {
        if (!elt->isDead()) {
            return false;
        }
    }
    return true;
}

Wave Game::getWave() {
    return wave;
}

double Game::getWaveCountdown() {
    return waveCountdown;
}

double Game::getDefaultWaveCountdown() {
    return defaultWaveCoutdown;
}

void Game::spawnEnemies(EnemyType type, int nb)
{
    const int SCREEN_WIDTH = 1080;
    const int SCREEN_HEIGHT = 720;
    int x, y;

    random_device rd;
    default_random_engine eng(rd());
    uniform_int_distribution<int> distr(0, 3);
    uniform_int_distribution<int> distrX(0, SCREEN_WIDTH);
    uniform_int_distribution<int> distrY(0, SCREEN_HEIGHT);

    // Définir une taille de décalage pour chaque type d'ennemi
    int offset = 16;
    switch (type) {
    case SOLDIER: offset = 32; break;
    case TANK:
    case UFO: offset = 48; break;
    case GENERAL:
    case ROBOT: offset = 64; break;
    case KRAKEN: offset = 96; break;
    default: offset = 16; break;
    }

    for (int i = 0; i < nb; i++) {
        switch (distr(eng)) {
        case 0: // gauche
            x = -offset;
            y = distrY(eng);
            break;
        case 1: // droite
            x = SCREEN_WIDTH;
            y = distrY(eng);
            break;
        case 2: // haut
            y = -offset;
            x = distrX(eng);
            break;
        case 3: // bas
            y = SCREEN_HEIGHT;
            x = distrX(eng);
            break;
        }
        // Créer dynamiquement le bon type d'ennemi
        switch (type) {
        case SOLDIER:
            enemies->push_back(new Soldier(this, x, y));
            break;
        case SCOUT:
            enemies->push_back(new Scout(this, x, y));
            break;
        case KAMIKAZE:
            enemies->push_back(new Kamikaze(this, x, y));
            break;
        case SAPPER:
            enemies->push_back(new Sapper(this, x, y));
            break;
        case TANK:
            enemies->push_back(new Tank(this, x, y));
            break;
        case UFO:
            enemies->push_back(new Ufo(this, x, y));
            break;
        case JETPACK:
            enemies->push_back(new JetPack(this, x, y));
            break;
        case DRONE:
            enemies->push_back(new Drone(this, x, y));
            break;
        case GENERAL:
            enemies->push_back(new General(this, x, y));
            break;
        case KRAKEN:
            enemies->push_back(new Kraken(this, x, y));
            break;
        case ROBOT:
            enemies->push_back(new Robot(this, x, y));
            break;
        default:
            break;
        }
    }
}

void Game::setScore(int newScore){
    score = newScore;
    qDebug() << "Score after update:" << score;
}

void Game::addExplosion(double impactCenterX,double impactCenterY, int range, QColor color) {
    explosions.push_back(new Explosion{impactCenterX,impactCenterY,range,0.75,color});
}

std::vector<Explosion*>& Game::getExplosions() {
    return explosions;
}

void Game::addZap(double startX, double startY, double endX, double endY, double duration) {
    Zap* newZap = new Zap();
    newZap->startX = startX;
    newZap->startY = startY;
    newZap->endX = endX;
    newZap->endY = endY;
    newZap->duration = duration;
    zaps.push_back(newZap);
}

std::vector<Zap*>& Game::getZaps() {
    return zaps;
}

void Game::addFire(double startX, double startY, double endX, double endY, int radius)
{
    fires.push_back(new Fire{startX, startY, endX, endY, radius, 0.5});
}

std::vector<Fire*>& Game::getFires()
{
    return fires;
}

void Game::setPause(bool value) {
    if (!value) {
        dtChrono.restart();
    }
    paused = value;
}

bool Game::isPaused() {
    return paused;
}

QString Game::getLastError() {
    return lastError;
}

void Game::addLaser(QRect rect, double duration) {
    Laser* newLaser = new Laser();
    newLaser->rect = rect;
    newLaser->duration = duration;
    lasers.push_back(newLaser);
}

std::vector<Laser*>& Game::getLasers() {
    return lasers;
}

/**
* @brief Game ::generateObstaclesInChunk
*
* Randomly generates obstacles in a given chunk if that chunk has not yet been explored.
*
* @param chunkX X coordinate of the chunk.
* @param chunkY Y coordinate of the chunk.
*/
void Game::generateObstaclesInChunk(int chunkX, int chunkY) {
    QPoint chunkCoords(chunkX, chunkY);
    if (exploredChunks.contains(chunkCoords)) {
        return;
    }
    qDebug() << "Génération d'obstacles pour le chunk : " << chunkX << ", " << chunkY;

    exploredChunks.insert(chunkCoords);

    int startX = chunkX * CHUNK_SIZE;
    int startY = chunkY * CHUNK_SIZE;
    int endX = startX + CHUNK_SIZE;
    int endY = startY + CHUNK_SIZE;

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> disObstacleCount(1, 3);
    std::uniform_int_distribution<> disX(startX, endX - 1);
    std::uniform_int_distribution<> disY(startY, endY - 1);

    int numberOfObstacles = disObstacleCount(gen);

    for (int i = 0; i < numberOfObstacles; ++i) {
        int obstacleX = disX(gen);
        int obstacleY = disY(gen);

        if (isLocationAvailable(obstacleX, obstacleY, 1, 1)) {
            build(ROCK, obstacleX, obstacleY);
        } else {

        }
    }
}

