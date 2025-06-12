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
#include "QDebug"
using namespace std;

Game::Game(QObject *parent): QObject{parent}
{
    timer = new QTimer(this);
    timer->setInterval(20);

    enemies = new std::vector<Enemy *>;
    obstacles = new std::vector<Obstacle *>;
    projectiles = new std::vector<Projectile *>;

    connect(timer, SIGNAL(timeout()), this, SLOT(gameLoop()));
}

Game::~Game() {
    delete timer;
    emptyVectors();
    delete enemies;
    delete obstacles;
    delete projectiles;
    for (Zap* zap : zaps)
    {
        delete zap;
    }
    zaps.clear();
    for (Explosion* exp : explosions)
    {
        delete exp;
    }
    explosions.clear();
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
            if (b->isDisabled()) {
                continue; // Ignore les bâtiments désactivés
            }
            if (!b->isBroken()) {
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
        std::vector<Building *> buildings;
        for (std::vector<Obstacle *>::iterator it = obstacles->begin(); it != obstacles->end(); ++it) {
            if (Building *b = dynamic_cast<Building *>(*it)) {
                if (b->getEnergyConsumption() > 0) {
                    buildings.push_back(b);
                }
            }
        }
        std::random_device rd;
        std::default_random_engine eng(rd());
        std::uniform_int_distribution<int> distr(0, buildings.size() - 1);
        while (energyConsumption > maxEnergy) {
            Building *toDisable = buildings.at(distr(eng));
            energyConsumption -= toDisable->getEnergyConsumption();
            toDisable->setDisabledState(true);
        }
    }

    waveCountdown -= delta;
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
    else if (waveCountdown <= 0) {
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
            spawnEnemies(ROBOT, wave.getNumberRobot());



        }
    }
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
        } else {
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

// ajout kox affichage ennemies
void Game::spawnSoldier(int x, int y) {
    Soldier* newSoldier = new Soldier(this, x, y);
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

    switch (type) {
    case CANNON:
        if (consumeMatter(Building::DEFAULT_CANNON_BUILDING_COST)) {
            newBuilding = new Cannon(this, buildX, buildY,orientation);
        }
        break;
    case SOLAR:
        if (consumeMatter(Building::DEFAULT_SOLAR_PANEL_BUILDING_COST)) {
            newBuilding = new SolarPanel(this, buildX, buildY);
        }
        break;
    case EXTRACTOR:
        if (consumeMatter(Building::DEFAULT_EXTRACTOR_BUILDING_COST)) {
            newBuilding = new Extractor(this, buildX, buildY);
        }
        break;
    case WALL:
        if (consumeMatter(Building::DEFAULT_WALL_BUILDING_COST)) {
            newBuilding = new Wall(this, buildX, buildY);
        }
        break;
    case MINIGUN:
        if (consumeMatter(Building::DEFAULT_MINIGUN_BUILDING_COST)) {
            newBuilding = new Minigun(this, buildX, buildY,orientation);
        }
        break;
    case GIGALASER:
        if (consumeMatter(2)) {
            newBuilding = new GigaLaser(this, buildX, buildY,orientation);
        }
        break;

    case ROCKETLAUNCHER:
        if (consumeMatter(Building::DEFAULT_ROCKET_LAUNCHER_BUILDING_COST)) {
            newBuilding = new RocketLauncher(this, buildX, buildY,orientation);
        }
        break;
    case SPADEFLOOR:
        if (consumeMatter(Building::DEFAULT_SPADEFLOOR_BUILDING_COST)) {
            newBuilding = new SpadeFloor(this, buildX, buildY,orientation);
        }
        break;
    case SHOCKWAVEGRENADELAUNCHER:
        if (consumeMatter(Building::DEFAULT_SHOCKWAVE_BUILDING_COST)) {
            newBuilding = new ShockwaveGrenadeLauncher(this, buildX, buildY,orientation);
        }
        break;
    case TESLA:
        if (consumeMatter(Building::DEFAULT_TESLA_BUILDING_COST)) {
            newBuilding = new Tesla(this, buildX, buildY,orientation);
        }
        break;
    case FLAMETHROWER:
        if (consumeMatter( 0 )) {
            newBuilding = new Flamethrower(this, buildX, buildY,orientation);
        }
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

    if (newBuilding && isLocationAvailable(newBuilding)) {
        obstacles->push_back(newBuilding);
        for (int i = buildX; i < buildX + newBuilding->getWidth(); i++) {
            for (int j = buildY; j < buildY + newBuilding->getHeight(); j++) {
                cases.insert({{i, j}, newBuilding});
            }
        }
        return true;
    }
    else {
        delete newBuilding;
        return false;
    }
}

bool Game::isLocationAvailable(int x, int y, int width, int height) {
    for (int i = x; i < x+width; i++) {
        for (int j = y; j < y+height; j++) {
            if (cases.count({i, j})) {
                Building *b = dynamic_cast<Building *>(cases.at({i, j}));
                if (b != nullptr && !b->isBroken()) {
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
    int x,y;
    random_device rd;
    default_random_engine eng(rd());

    switch (type) {
    case SOLDIER:
        for (int i=0; i<nb;i++)
        {
            uniform_int_distribution<int> distr(0, 3); //1080 720
            uniform_int_distribution<int> distrX(0, SCREEN_WIDTH );
            uniform_int_distribution<int> distrY(0, SCREEN_HEIGHT);
            switch (distr(eng))
            {
            case 0:
                x=-32;
                y=distrY(eng);
                break;

            case 1:
                x=SCREEN_WIDTH;
                y=distrY(eng);
                break;
            case 2:

                y=-32;
                x=distrX(eng);
                break;

            case 3:
                y=SCREEN_HEIGHT;
                x=distrX(eng);
                break;
            default:
                break;
            }

            Soldier* newSoldier = new Soldier(this,x , y);
            enemies->push_back(newSoldier);
        }

        break;
    case SCOUT:
        for (int i = 0; i < nb; i++) {
            uniform_int_distribution<int> distr(0, 3);
            uniform_int_distribution<int> distrX(0, SCREEN_WIDTH);
            uniform_int_distribution<int> distrY(0, SCREEN_HEIGHT);

            switch (distr(eng)) {
            case 0:
                x = -16;
                y = distrY(eng);
                break;
            case 1:
                x = SCREEN_WIDTH;
                y = distrY(eng);
                break;
            case 2:
                y = -16;
                x = distrX(eng);
                break;
            case 3:
                y = SCREEN_HEIGHT;
                x = distrX(eng);
                break;
            }

            Scout* newScout = new Scout(this, x, y);
            enemies->push_back(newScout);
        }
        break;
    case KAMIKAZE:
        for (int i = 0; i < nb; i++) {
            uniform_int_distribution<int> distr(0, 3);
            uniform_int_distribution<int> distrX(0, SCREEN_WIDTH);
            uniform_int_distribution<int> distrY(0, SCREEN_HEIGHT);

            switch (distr(eng)) {
            case 0:
                x = -16;
                y = distrY(eng);
                break;
            case 1:
                x = SCREEN_WIDTH;
                y = distrY(eng);
                break;
            case 2:
                y = -16;
                x = distrX(eng);
                break;
            case 3:
                y = SCREEN_HEIGHT;
                x = distrX(eng);
                break;
            }

            Kamikaze* newKamikaze = new Kamikaze(this, x, y);
            enemies->push_back(newKamikaze);
        }
        break;
    case SAPPER:
        for (int i = 0; i < nb; i++) {
            uniform_int_distribution<int> distr(0, 3);
            uniform_int_distribution<int> distrX(0, SCREEN_WIDTH);
            uniform_int_distribution<int> distrY(0, SCREEN_HEIGHT);

            switch (distr(eng)) {
            case 0:         // Apparition à gauche
                x = -16;
                y = distrY(eng);
                break;
            case 1:         // Apparition à droite
                x = SCREEN_WIDTH;
                y = distrY(eng);
                break;
            case 2:         // Apparition en haut
                y = -16;
                x = distrX(eng);
                break;
            case 3:         // Apparition en bas
                y = SCREEN_HEIGHT;
                x = distrX(eng);
                break;
            }

            Sapper* newSapper = new Sapper(this, x, y);
            enemies->push_back(newSapper);
        }
        break;
    case TANK:
        for (int i = 0; i < nb; i++) {
            uniform_int_distribution<int> distr(0, 3);
            uniform_int_distribution<int> distrX(0, SCREEN_WIDTH);
            uniform_int_distribution<int> distrY(0, SCREEN_HEIGHT);

            switch (distr(eng)) {
            case 0:
                x = -48;  // hitbox plus grande
                y = distrY(eng);
                break;
            case 1:
                x = SCREEN_WIDTH;
                y = distrY(eng);
                break;
            case 2:
                y = -48;
                x = distrX(eng);
                break;
            case 3:
                y = SCREEN_HEIGHT;
                x = distrX(eng);
                break;
            }

            Tank* newTank = new Tank(this, x, y);
            enemies->push_back(newTank);
        }
        break;
    case UFO:
        for (int i = 0; i < nb; i++) {
            uniform_int_distribution<int> distr(0, 3);
            uniform_int_distribution<int> distrX(0, SCREEN_WIDTH);
            uniform_int_distribution<int> distrY(0, SCREEN_HEIGHT);

            switch (distr(eng)) {
            case 0:
                x = -48;
                y = distrY(eng);
                break;
            case 1:
                x = SCREEN_WIDTH;
                y = distrY(eng);
                break;
            case 2:
                y = -48;
                x = distrX(eng);
                break;
            case 3:
                y = SCREEN_HEIGHT;
                x = distrX(eng);
                break;
            }

            Ufo* newUFO = new Ufo(this, x, y);
            enemies->push_back(newUFO);
        }
        break;
    case JETPACK:
        for (int i = 0; i < nb; i++) {
            uniform_int_distribution<int> distr(0, 3);
            uniform_int_distribution<int> distrX(0, SCREEN_WIDTH);
            uniform_int_distribution<int> distrY(0, SCREEN_HEIGHT);

            switch (distr(eng)) {
            case 0:
                x = -32;
                y = distrY(eng);
                break;
            case 1:
                x = SCREEN_WIDTH;
                y = distrY(eng);
                break;
            case 2:
                y = -32;
                x = distrX(eng);
                break;
            case 3:
                y = SCREEN_HEIGHT;
                x = distrX(eng);
                break;
            }

            JetPack* newJetPack = new JetPack(this, x, y);
            enemies->push_back(newJetPack);
        }
        break;
    case DRONE:
        for (int i = 0; i < nb; i++) {
            uniform_int_distribution<int> distr(0, 3);
            uniform_int_distribution<int> distrX(0, SCREEN_WIDTH);
            uniform_int_distribution<int> distrY(0, SCREEN_HEIGHT);

            switch (distr(eng)) {
            case 0:
                x = -16; // entrée gauche
                y = distrY(eng);
                break;
            case 1:
                x = SCREEN_WIDTH; // entrée droite
                y = distrY(eng);
                break;
            case 2:
                y = -16; // entrée haut
                x = distrX(eng);
                break;
            case 3:
                y = SCREEN_HEIGHT; // entrée bas
                x = distrX(eng);
                break;
            }

            Drone* newDrone = new Drone(this, x, y);
            enemies->push_back(newDrone);
        }
        break;
    case GENERAL:
        for (int i = 0; i < nb; i++) {
            uniform_int_distribution<int> distr(0, 3);
            uniform_int_distribution<int> distrX(0, SCREEN_WIDTH);
            uniform_int_distribution<int> distrY(0, SCREEN_HEIGHT);

            switch (distr(eng)) {
            case 0:
                x = -64;  // Entrée par la gauche
                y = distrY(eng);
                break;
            case 1:
                x = SCREEN_WIDTH;  // Entrée par la droite
                y = distrY(eng);
                break;
            case 2:
                y = -64;  // Entrée par le haut
                x = distrX(eng);
                break;
            case 3:
                y = SCREEN_HEIGHT;  // Entrée par le bas
                x = distrX(eng);
                break;
            }

            General* newGeneral = new General(this, x, y);
            enemies->push_back(newGeneral);
        }
        break;

    case KRAKEN:
        for (int i = 0; i < nb; i++) {
            uniform_int_distribution<int> distr(0, 3);
            uniform_int_distribution<int> distrX(0, SCREEN_WIDTH);
            uniform_int_distribution<int> distrY(0, SCREEN_HEIGHT);

            switch (distr(eng)) {
            case 0: // gauche
                x = -96;
                y = distrY(eng);
                break;
            case 1: // droite
                x = SCREEN_WIDTH;
                y = distrY(eng);
                break;
            case 2: // haut
                y = -96;
                x = distrX(eng);
                break;
            case 3: // bas
                y = SCREEN_HEIGHT;
                x = distrX(eng);
                break;
            }

            Kraken* newKraken = new Kraken(this, x, y);
            enemies->push_back(newKraken);
        }
        break;
    case ROBOT:
        for (int i = 0; i < nb; i++) {
            uniform_int_distribution<int> distr(0, 3);
            uniform_int_distribution<int> distrX(0, SCREEN_WIDTH);
            uniform_int_distribution<int> distrY(0, SCREEN_HEIGHT);

            switch (distr(eng)) {
            case 0: // gauche
                x = -64;
                y = distrY(eng);
                break;
            case 1: // droite
                x = SCREEN_WIDTH;
                y = distrY(eng);
                break;
            case 2: // haut
                y = -64;
                x = distrX(eng);
                break;
            case 3: // bas
                y = SCREEN_HEIGHT;
                x = distrX(eng);
                break;
            }

            Robot* newRobot = new Robot(this, x, y);
            enemies->push_back(newRobot);
        }
        break;
    default:
        break;
    }
}

void Game::setScore(int NewScore){
    score = NewScore;
    qDebug() << "Score after update:" << score;
}

void Game::addExplosion(double impactCenterX,double impactCenterY, int range, QColor color)
{
    explosions.push_back(new Explosion{impactCenterX,impactCenterY,range,0.75,color});
}

std::vector<Explosion*>& Game::getExplosions()
{
    return explosions;
}

void Game::addZap(double startX, double startY, double endX, double endY, double duration)
{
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
