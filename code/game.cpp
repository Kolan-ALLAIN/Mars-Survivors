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

/**
 * @brief Constructs a new Game object.
 *
 * Initializes the game environment, sets up the timer, and allocates vectors for game entities.
 *
 * @param parent The parent QObject.
 */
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

/**
 * @brief Destroys the Game object.
 *
 * Frees dynamically allocated memory and clears all game vectors.
 */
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

/**
 * @brief Clears and deletes all dynamically allocated objects in enemy, obstacle, and projectile vectors.
 */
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

/**
 * @brief Main game loop executed at regular intervals.
 *
 * Handles updates for enemies, buildings, energy management, projectile cleanup,
 * and wave progression. Emits victory or defeat signals when appropriate.
 */
void Game::gameLoop() {
    if (gameFinished) {
        qDebug() << "Game fini 1";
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
    // if (wave.getWaveNumber() >= WAVE_MAX) {
    //     gameFinished = true;
    //     emit playerWon();
    //     return;
    // }
    // else if (waveCountdown <= 0 && !lastWave) {
    //     wave.increaseWave();
    //     score += 50;
    //     if (wave.getWaveNumber() != WAVE_MAX - 1) {
    //         waveCountdown = defaultWaveCoutdown ;
    //         spawnEnemies(SCOUT, wave.getNumberScout());
    //         spawnEnemies(SOLDIER, wave.getNumberSoldier());
    //         spawnEnemies(SAPPER, wave.getNumberSapper());
    //         spawnEnemies(TANK, wave.getNumberTank());
    //         spawnEnemies(KAMIKAZE, wave.getNumberKamikaze());
    //         spawnEnemies(DRONE, wave.getNumberDrone());
    //         spawnEnemies(UFO, wave.getNumberUFO());
    //         spawnEnemies(JETPACK, wave.getNumberJetPack());
    //         spawnEnemies(KRAKEN, wave.getNumberKraken());
    //         spawnEnemies(GENERAL, wave.getNumberGeneral());
    //     }
    // }

    bool allEnemiesDead = std::all_of(enemies->begin(), enemies->end(),
                                      [](Enemy* e) { return e->isDead(); });
    if (lastWave && allEnemiesDead) {
        qDebug() << "Game fini";

        gameFinished = true;
        emit playerWon();
        return;
    }
}

/**
 * @brief Launches the rocket.
 *
 * Sets the @c rocketLauch flag to @c true, indicating that the rocket
 * has been launched and triggering any related game‑logic checks.
 *
 * @note  The function name is spelled <em>lauchRocket()</em> and the flag
 *        is <em>rocketLauch</em>. If these are typos, consider renaming
 *        them to <em>launchRocket()</em> and <em>rocketLaunch</em> (or
 *        similar) for clarity and consistency.
 */
void Game::lauchRocket()
{
    rocketLauch=true;
}

/**
 * @brief Starts the game.
 *
 * Resets game variables and timers, clears old objects, and emits a start signal.
 */
void Game::startGame() {
    emptyVectors();
    gameFinished = false;
    waveCountdown = 30.0;
    wave.resetWave();
    currentMatter = 350;
    dtChrono.start();
    gameChrono.start();
    timer->start();
    paused = false;
    lastWave = false;
    rocketLauch = false;
    exploredChunks.clear();
    generateObstaclesInChunk(0, 0);

    emit gameStarted();
}

/**
 * @brief Starts the next enemy wave.
 *
 * Deletes remaining enemies, removes broken buildings, resets weapons,
 * and clears all active projectiles.
 */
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

/**
 * @brief Returns a pointer to the Database object.
 *
 * @return Database* The game database instance.
 */
Database *Game::getDb() {
    return db;
}

/**
 * @brief Gets the current matter value.
 *
 * @return int The current amount of matter available to the player.
 */
int Game::getCurrentMatter() {
    return currentMatter;
}

/**
 * @brief Gets the maximum energy produced.
 *
 * @return int The total energy produced by all buildings.
 */
int Game::getMaxEnergy() {
    return maxEnergy;
}

/**
 * @brief Gets the remaining available energy.
 *
 * @return int The difference between max energy and energy consumption.
 */
int Game::getAvailableEnergy() {
    return maxEnergy - energyConsumption;
}

/**
 * @brief Gets the elapsed game time in seconds.
 *
 * @return double The game time in seconds.
 */
double Game::getGameTime() {
    return gameChrono.elapsed() / 1000.0;
}

/**
 * @brief Gets the list of all current enemies.
 *
 * @return std::vector<Enemy *> * Pointer to the vector of enemies.
 */
std::vector<Enemy *> *Game::getEnemies() {
    return enemies;
}

/**
 * @brief Gets the list of all current projectiles.
 *
 * @return std::vector<Projectile *> * Pointer to the vector of projectiles.
 */
std::vector<Projectile *> *Game::getProjectiles() {
    return projectiles;
}

/**
 * @brief Gets a list of enemies near a given coordinate.
 *
 * @param x X-coordinate of the search center.
 * @param y Y-coordinate of the search center.
 * @param radius Radius of the search area.
 *
 * @return std::vector<Enemy *> * Pointer to a vector containing nearby enemies.
 */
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

/**
 * @brief Returns the obstacle at the specified grid coordinates.
 *
 * @param x X coordinate.
 * @param y Y coordinate.
 * @return Obstacle* Pointer to the obstacle if present, nullptr otherwise.
 */
Obstacle *Game::getObstacle(int x, int y) {
    if (cases.find({x, y}) != cases.end()) {
        return cases.at({x, y});
    }
    else {
        return nullptr;
    }
}

/**
 * @brief Returns the list of all current obstacles.
 *
 * @return std::vector<Obstacle*>* Pointer to the vector of obstacles.
 */
std::vector<Obstacle *> *Game::getObstacles() {
    return obstacles;
}

/**
 * @brief Attempts to build a building of the given type at the specified position and orientation.
 *
 * @param type The type of building to construct.
 * @param buildX The X coordinate for the building.
 * @param buildY The Y coordinate for the building.
 * @param orientation The orientation of the building.
 * @return true If the building was successfully placed.
 * @return false If construction failed (e.g., insufficient matter or position not available).
 */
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
        if (isLocationAvailable(newRock))
        {
            obstacles->push_back(newRock);
            for (int i = buildX; i < buildX + newRock->getWidth(); i++) {
                for (int j = buildY; j < buildY + newRock->getHeight(); j++) {
                    cases.insert({{i, j}, newRock});
                }
            }
        }
    }
    delete newBuilding;
    return false;
}

/**
 * @brief Checks whether a specified rectangular area is available for placing an obstacle.
 *
 * @param x Top-left X coordinate.
 * @param y Top-left Y coordinate.
 * @param width Width of the area.
 * @param height Height of the area.
 * @return true If the area is free or contains only broken buildings.
 * @return false Otherwise.
 */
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

/**
 * @brief Checks if the location for a given obstacle is available.
 *
 * @param obstacle Pointer to the obstacle.
 * @return true If the location is free.
 * @return false Otherwise.
 */
bool Game::isLocationAvailable(Obstacle *obstacle) {
    return isLocationAvailable(obstacle->getX(), obstacle->getY(), obstacle->getWidth(), obstacle->getHeight());
}

/**
 * @brief Returns the current player score.
 *
 * @return int Player's score.
 */
int Game::getGameScore() {
    return score;
}

/**
 * @brief Stops the main game timer.
 */
void Game::endTimers() {
    timer->stop();
}


/**
 * @brief Attempts to consume a given amount of matter.
 *
 * @param matter The amount of matter to consume.
 * @return true If enough matter is available and consumed.
 * @return false Otherwise.
 */
bool Game::consumeMatter(int matter) {
    if (matter > currentMatter){
        return false;
    }
    currentMatter -= matter;
    return true;
}

/**
 * @brief Adds a specified amount of matter to the current pool.
 *
 * @param nb The amount to add.
 */
void Game::addMatter(int nb)
{
    currentMatter+=nb;
}

/**
 * @brief Adds a projectile to the game.
 *
 * @param projectile Pointer to the projectile to add.
 */
void Game::addProjectile(Projectile* projectile) {
    if (projectile) {
        projectiles->push_back(projectile);
    }
}

/**
 * @brief Checks if all enemies in the current wave are dead.
 *
 * @return true If all enemies are dead.
 * @return false Otherwise.
 */
bool Game::isWaveComplete() {
    //cherche pour chaque ennemi s'il est mort ou non et renvoie true ou false en fonction de s'il est vivant ou non
    for (Enemy *elt: *enemies) {
        if (!elt->isDead()) {
            return false;
        }
    }
    return true;
}

/**
 * @brief Returns the current wave object.
 *
 * @return Wave The current wave.
 */
Wave Game::getWave() {
    return wave;
}

/**
 * @brief Returns the remaining time before the next wave starts.
 *
 * @return double Time in seconds.
 */
double Game::getWaveCountdown() {
    return waveCountdown;
}

/**
 * @brief Returns the default countdown duration for waves.
 *
 * @return double Default wave countdown in seconds.
 */
double Game::getDefaultWaveCountdown() {
    return defaultWaveCoutdown;
}

/**
 * @brief Spawns enemies of the specified type and count around the edges of the screen.
 *
 * @param type Type of enemy to spawn.
 * @param nb Number of enemies to spawn.
 */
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
        default:
            return;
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

/**
 * @brief Sets the game score to a specific value.
 *
 * @param newScore New score to set.
 */
void Game::setScore(int newScore){
    score = newScore;
    qDebug() << "Score after update:" << score;
}

/**
 * @brief Adds an explosion effect to the game.
 *
 * @param impactCenterX X coordinate of the explosion center.
 * @param impactCenterY Y coordinate of the explosion center.
 * @param range Radius of the explosion.
 * @param color Color of the explosion.
 */
void Game::addExplosion(double impactCenterX,double impactCenterY, int range, QColor color) {
    explosions.push_back(new Explosion{impactCenterX,impactCenterY,range,0.75,color});
}

/**
 * @brief Returns the list of ongoing explosions.
 *
 * @return std::vector<Explosion*>& Reference to the explosion vector.
 */
std::vector<Explosion*>& Game::getExplosions() {
    return explosions;
}

/**
 * @brief Adds a zap effect (electric arc) to the game.
 *
 * @param startX Starting X position.
 * @param startY Starting Y position.
 * @param endX Ending X position.
 * @param endY Ending Y position.
 * @param duration Duration in seconds.
 */
void Game::addZap(double startX, double startY, double endX, double endY, double duration) {
    Zap* newZap = new Zap();
    newZap->startX = startX;
    newZap->startY = startY;
    newZap->endX = endX;
    newZap->endY = endY;
    newZap->duration = duration;
    zaps.push_back(newZap);
}

/**
 * @brief Returns the list of ongoing zap effects.
 *
 * @return std::vector<Zap*>& Reference to the zap vector.
 */
std::vector<Zap*>& Game::getZaps() {
    return zaps;
}

/**
 * @brief Adds a fire effect to the game.
 *
 * @param startX Starting X coordinate.
 * @param startY Starting Y coordinate.
 * @param endX Ending X coordinate.
 * @param endY Ending Y coordinate.
 * @param radius Radius of fire effect.
 */
void Game::addFire(double startX, double startY, double endX, double endY, int radius)
{
    fires.push_back(new Fire{startX, startY, endX, endY, radius, 0.5});
}

/**
 * @brief Returns the list of current fires.
 *
 * @return std::vector<Fire*>& Reference to the fire vector.
 */
std::vector<Fire*>& Game::getFires()
{
    return fires;
}

/**
 * @brief Pauses or unpauses the game.
 *
 * @param value True to pause, false to resume.
 */
void Game::setPause(bool value) {
    if (!value) {
        dtChrono.restart();
    }
    paused = value;
}

/**
 * @brief Checks whether the game is currently paused.
 *
 * @return true If the game is paused.
 * @return false Otherwise.
 */
bool Game::isPaused() {
    return paused;
}

/**
 * @brief Returns the last error message triggered by game logic (e.g., failed build).
 *
 * @return QString The last error message.
 */
QString Game::getLastError() {
    return lastError;
}

/**
 * @brief Adds a laser effect to the game.
 *
 * @param rect Area affected by the laser.
 * @param duration Duration of the laser effect in seconds.
 */
void Game::addLaser(QRect rect, double duration) {
    Laser* newLaser = new Laser();
    newLaser->rect = rect;
    newLaser->duration = duration;
    lasers.push_back(newLaser);
}

/**
 * @brief Returns the list of active laser effects.
 *
 * @return std::vector<Laser*>& Reference to the laser vector.
 */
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

