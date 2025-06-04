#include "gamedisplay.h"
#include "ui_gamedisplay.h"
#include "buildings/obstacle.h"
#include "enemies/enemy.h" // For Obstacle* type and its getters (getX, getY, etc.)

GameDisplay::GameDisplay(QWidget* parent): QWidget(parent), ui(new Ui::GameDisplay) {
    ui->setupUi(this);
    game = new Game();

    // Spawn a soldier via the Game class instance
    game->spawnSoldier(100, 150); // Example position for the soldier
    game->spawnSoldier(150, 250); // Spawn another one for testing
    game->spawnSoldier(200, 100);
    game->spawnSoldier(1000, 250);

    // Build a cannon (type, x, y, width, height)
    game->build(CANNON, 50, 50, 40, 40);
    game->build(CANNON, 300, 150, 40, 40);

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

    QPainter painter(this);
    drawGround(&painter);

    Q_UNUSED(event);


}

void GameDisplay::draw()
{
    QPainter painter(this);
    drawInterface(&painter);
    drawBuildings(&painter);
    drawEnemies(&painter);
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

    painter->setPen(Qt::darkBlue);
    painter->setBrush(Qt::blue);

    for ( Obstacle* obstacle : obstacles)
    {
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

void GameDisplay::drawEnemies(QPainter *painter)
{
    if (!game || !painter)
        return;

    std::vector<Enemy*> enemies = game->getEnemies(); // Récupère la liste des ennemis

    // Choisis des couleurs pour les ennemis (par exemple, rouge)
    painter->setPen(Qt::darkRed);
    painter->setBrush(Qt::red);

    for (Enemy* enemy : enemies)
    {
        if (enemy) // Vérifie que le pointeur n'est pas nul
        {
            QRect rect(enemy->getX(), enemy->getY(),
                       enemy->getW(), enemy->getH());
            painter->drawRect(rect);

            // Optionnel: Dessiner une barre de vie pour l'ennemi
            // if (enemy->getMaxHp() > 0) {
            //     double healthPercentage = (double)enemy->getCurrentHp() / enemy->getMaxHp();
            //     painter->setBrush(Qt::green);
            //     painter->setPen(Qt::NoPen);
            //     painter->drawRect(enemy->getX(), enemy->getY() - 6, // Un peu au-dessus de l'ennemi
            //                       (int)(enemy->getWidth() * healthPercentage), 4); // Largeur proportionnelle à la vie

            //     // Remettre le pen et brush pour le prochain ennemi si nécessaire
            //     painter->setPen(Qt::darkRed);
            //     painter->setBrush(Qt::red);
            // }
        }
    }
}




