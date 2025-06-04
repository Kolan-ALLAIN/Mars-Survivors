#include "gamedisplay.h"
#include "ui_gamedisplay.h"
#include "buildings/obstacle.h"
#include "enemies/enemy.h" // For Obstacle* type and its getters (getX, getY, etc.)
#include "buildings/rocket.h"

GameDisplay::GameDisplay(QWidget* parent): QWidget(parent), ui(new Ui::GameDisplay) {
    ui->setupUi(this);
    game = new Game();


    // =====================================================================
    // PROGRAMME DE TESTE !!!
    // =====================================================================

    // Spawn a soldier via the Game class instance
    game->spawnSoldier(50, 50 + 90);
    game->spawnSoldier(50, 50 + 140);
    game->spawnSoldier(50, 50 + 190);

    // Build a cannon (type, x, y, width, height)
    game->build(CANNON, 50, 50, 20, 20);
    //game->build(CANNON, 300, 150, 40, 40);

    // build la fusée
    game->build(ROCKET, 400, 200, 40, 80);

    std::vector<Enemy *> g = game->getEnemies();
    std::vector<Obstacle *> h = game->getObstacles();
    std::vector<Weapon*> weapons;

    for (Obstacle* obs : h) {
        if (Weapon* w = dynamic_cast<Weapon*>(obs)) {
            weapons.push_back(w);
        }
    }
    weapons[0]->setRange(10000);
    weapons[0]->setTarget(g[0]);

    // Start the game logic (which includes enemy updates)
    timer = new QTimer(this);
    timer->setInterval(20); // 16 pour ~60 fps

    connect(timer, SIGNAL(timeout()), this, SLOT(draw()));
    connect(game, SIGNAL(playerWon()), parent, SLOT(goToVictory()));
    connect(game, SIGNAL(playerLost()), parent, SLOT(goToGameOver()));
}

GameDisplay::~GameDisplay() {
    delete ui;
    delete game;
    delete timer;
}

Game *GameDisplay::getGame() {
    return game;
}

void GameDisplay::startDrawing() {
    timer->start();
}

void GameDisplay::stopDrawing() {
    timer->stop();
}

// La fonction de dessin
// void GameDisplay::paintEvent(QPaintEvent *event) {
//     Q_UNUSED(event); // Pour éviter un avertissement de variable non utilisée

//     // QPainter est l'outil de dessin de Qt
//     QPainter painter(this);

//     // Fond noir
//     painter.fillRect(rect(), Qt::black);

//     // On dessine le soldat
//     //painter.setBrush(Qt::green); // On choisit la couleur de remplissage
//     // On dessine un rectangle à la position de notre soldat
//     // painter.drawRect((int)m_soldier->getX(), (int)m_soldier->getY(), 32, 32);


//

// }

void GameDisplay::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    drawGround(&painter);
    drawInterface(&painter);
    drawBuildings(&painter);
    drawEnemy(&painter);
    drawProjectiles(&painter);

}

void GameDisplay::draw()
{
    /*
    QPainter painter(this);
    drawInterface(&painter);
    drawBuildings(&painter);
    drawEnemies(&painter);
    drawProjectiles(&painter);
*/
}



void GameDisplay::drawGround(QPainter *painter)
{
    QColor marsColor(201, 97, 42);
    painter->setBrush(marsColor);
    painter->setPen(Qt::NoPen);

    int groundHeight = 720; // hauteur du sol en pixels (à ajuster)

    painter->drawRect(0, height() - groundHeight, width(), groundHeight);
}


void GameDisplay::drawInterface(QPainter *painter)
{

    //
    ui->label_elec->setText(QString::number(game->getAvailableEnergy())+"/"+QString::number(game->getMaxEnergy()));
    qDebug()<<game->getAvailableEnergy();
    ui->label_mat->setText(QString::number(game->getCurrentMatter()));
    QString qstring;
    if(!game->isWaveComplete())
    {
        qstring = "Attaque en cours!";
    }
    else
        qstring = "L'attaque approche";
    ui->label_attack->setText(qstring);
    ui->label_nextwave->setText(QString::number(game->getWaveCountDown()));
    ui->label_wave->setText(QString::number(game->getWave().getWaveNumber()));
}
    // To ensure continuous updates visually if game logic changes:
    // You might want to call this->update() at the end of game->gameLoop()
    // or have game emit a signal that GameDisplay connects to, calling this->update().
    // For now, Qt's event loop and the timer in Game should handle repaints.
void GameDisplay::drawBuildings(QPainter *painter)
{
    if (!game || !painter)
        return;

    std::vector<Obstacle*> obstacles = game->getObstacles();
    for (Obstacle* obstacle : obstacles)
    {
        if (!obstacle) continue; // Sécurité

        Rocket* rocket_ptr = dynamic_cast<Rocket*>(obstacle); // Essaie de caster en Rocket

        if (rocket_ptr) {
            // C'est une fusée ! Dessinons-la en gris/blanc.
            painter->setPen(Qt::darkGray);
            painter->setBrush(Qt::lightGray); // Couleur pour la fusée
        } else {
            // C'est un autre type de bâtiment (ex: Cannon)
            painter->setPen(Qt::darkBlue);
            painter->setBrush(Qt::blue); // Couleur par défaut pour les autres bâtiments
        }

        QRect rect(obstacle->getX(), obstacle->getY(),
                   obstacle->getWidth(), obstacle->getHeight());
        painter->drawRect(rect);
    }
}
void GameDisplay::drawProjectiles(QPainter *painter)
{
    if (!game || !painter)
        return;

    std::vector<Projectile*> Projectiles = game->getProjectile();

    painter->setPen(Qt::darkGreen);
    painter->setBrush(Qt::green);

    for ( Projectile* Projectile : Projectiles)
    {
        QRect rect(Projectile->getX(), Projectile->getY(),
                   Projectile->getWidth(), Projectile->getHeight());

        painter->drawRect(rect);
    }
}

void GameDisplay::drawEnemy(QPainter *painter)
{
    if (!game || !painter)
        return;

    std::vector<Enemy*> Enemys = game->getEnemies();

    painter->setPen(Qt::darkRed);
    painter->setBrush(Qt::red);

    for ( Enemy* Enemy : Enemys)
    {
        QRect rect(Enemy->getX(), Enemy->getY(),
                   Enemy->getW(), Enemy->getH());

        painter->drawRect(rect);
    }
}

