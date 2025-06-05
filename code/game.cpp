#include "game.h"
#include "buildings/rocket.h"
#include "projectiles/buildingprojectile.h"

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
    emptyVectors();
    delete enemies;
    delete obstacles;
    delete projectiles;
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
}
// Assure-toi que "building.h" et "enemy.h" sont inclus en haut de ton fichier game.cpp
// et que la classe Game a accès aux types Building et Enemy.
// Tu auras aussi besoin de #include <vector> si ce n'est pas déjà fait.

void Game::gameLoop()
{

    if (gameFinished) {
        endTimers();
        return;
    }
    double delta = dtChrono.elapsed() / 1000.0;
    dtChrono.restart();

    energyConsumption = 0;
    maxEnergy = 0;

    // 1. Collecter tous les bâtiments actifs pour que les ennemis puissent les cibler.
    std::vector<Building*> activeBuildings;
    for (Obstacle* obs : *obstacles) { // Utilisation d'une boucle for-range pour la lisibilité
        Building* b = dynamic_cast<Building*>(obs);
        if (b && !b->isBroken() && !b->isDisabled()) { // S'assurer que le bâtiment est une cible valide
            activeBuildings.push_back(b);
        }
    }

    // Mettre à jour les ennemis et leur passer la liste des bâtiments
    for (std::vector<Enemy *>::iterator it = enemies->begin(); it != enemies->end();) {
        // --- Ligne modifiée ---
        (*it)->update(delta, activeBuildings);
        // Utilisation de -> pour la lisibilité et passage de activeBuildings
        // --- Fin de la ligne modifiée ---

        if ((*it)->isDead()) { // Utilisation de ->
            delete *it;
            it = enemies->erase(it);
        } else {
            ++it;
        }
    }

    // Mettre à jour les obstacles/bâtiments
    for (std::vector<Obstacle *>::iterator it = obstacles->begin(); it != obstacles->end();) {
        Building *b = dynamic_cast<Building *>(*it); // dynamic_cast une seule fois
        if (b) {
            b->update(delta); // L'update de Building ne prend que delta
            if (!b->isBroken()) { // Ne compter la consommation d'énergie que si le bâtiment n'est pas cassé
                energyConsumption += b->getEnergyConsumption();
            }

            Production *prod = dynamic_cast<Production *>(b);
            if (prod && !prod->isBroken()) { // Vérifier aussi si la production n'est pas cassée
                maxEnergy += prod->getEnergyProduction();
                currentMatter += prod->getMatterStock();
                // prod->clearMatterStock(); // Si la matière est collectée ici, il faut la remettre à zéro dans Production
            }

            if (b->isBroken()) {
                // Nettoyer cases quand un bâtiment est détruit
                // Attention: les coordonnées de getX/getY sont relatives à la grille/map
                // S'assurer que ces coordonnées sont correctes pour 'cases'
                for (int i = b->getX(); i < b->getX() + b->getWidth(); i++) {
                    for (int j = b->getY(); j < b->getY() + b->getHeight(); j++) {
                        // Si 'cases' est une map de std::pair<int,int> à autre chose:
                        cases.erase({i, j});
                    }
                }
                delete *it;
                it = obstacles->erase(it);
            } else {
                ++it;
            }
        } else {
            // Gérer le cas où ce n'est pas un Building mais un autre type d'Obstacle si nécessaire
            // Par exemple, (*it)->update(delta); si les Obstacles non-Building ont aussi un update.
            ++it;
        }
    }

    for (Projectile* pro : *projectiles) {
        if (!pro->hasTouched()) {
            pro->update(delta);
        }
    }


    // Mise à jour et nettoyage des projectiles
    int AFAC=0;
    for (std::vector<Projectile *>::iterator it = projectiles->begin(); it != projectiles->end();) {
        // Appeler update() quel que soit l'état pour permettre au projectile de marquer 'touched'
        (*it)->update(delta);

        // Si le projectile a touché (ou est invalide après update), supprimez-le
        if ((*it)->hasTouched()) {
            delete *it; // Libère la mémoire de l'objet
            it = projectiles->erase(it); // Supprime le pointeur du vecteur et obtient le prochain itérateur
        } else {
            ++it; // Passe à l'élément suivant si le projectile n'a pas touché
        }
        AFAC++;
    }
    qDebug()<<"Nombres de balles : "<<AFAC;

    waveCountdown -= delta;
    if (waveCountdown <= 0 && !gameFinished) { // Ajouter !gameFinished pour éviter d'émettre le signal plusieurs fois
        gameFinished = true;
        emit playerWon();
    }

}

void Game::startGame() {
    //emptyVectors();
    gameFinished = false;
    waveCountdown = 20.0;
    currentMatter = 150;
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

std::vector<Projectile *> *Game::getProjectiles() {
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
        if (50<= currentMatter)
        {
            newBuilding = new Cannon(this, buildX, buildY, width, height);
            currentMatter-=50;
        }

        break;
    case SOLAR:
        if (100<= currentMatter)
        {
            newBuilding = new SolarPanel(this, buildX, buildY, width, height);
            currentMatter-=100;
        }
        break;
    case EXTRACTOR:
        if (100<= currentMatter)
        {
            newBuilding = new Extractor(this, buildX, buildY, width, height );
            currentMatter-=100;
        }
        break;
        /*
    case SpadeFloor:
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
        break;
    */
    case ROCKET:
        newBuilding = new Rocket(this, buildX, buildY, width, height);
        break;
    /*
    case Wall:
        newBuilding = new Wall(nullptr, x, y, width, height, this);
        break; */
    default:
        return false;
    }

    if (isLocationAvailable(buildX, buildY, width, height ) && newBuilding!=nullptr )
    {
        obstacles->push_back(newBuilding  );
        for (int i = buildX; i < buildX + width; i++) {
            for (int j = buildY; j < buildY + height; j++) {
                cases.insert({{i, j}, newBuilding});
            }
        }
        return true;
    }else{
        //delete newBuilding;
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
