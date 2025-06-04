#include "gamedisplay.h"
#include "ui_gamedisplay.h"
#include "building/building.h" // For BuildingType::CANNON enum
#include "building/obstacle.h"     // For Obstacle* type and its getters (getX, getY, etc.)

GameDisplay::GameDisplay(QWidget* parent): QWidget(parent), ui(new Ui::GameDisplay) {
    ui->setupUi(this);

    game = new Game();

    connect(game, SIGNAL(playerWon()), parent, SLOT(goToVictory()));
    connect(game, SIGNAL(playerLost()), parent, SLOT(goToGameOver()));


    // Spawn a soldier via the Game class instance
    game->spawnSoldier(100, 150); // Example position for the soldier
    game->spawnSoldier(150, 250); // Spawn another one for testing
    game->spawnSoldier(200, 100);
    game->spawnSoldier(1000, 250);


    // Build a cannon
    // Parameters: type, x, y, width, height
    game->build(CANNON, 50, 50, 40, 40);
    game->build(CANNON, 300, 150, 40, 40);

    // Start the game logic (which includes enemy updates)
    game->startGame();
    // On crée et configure le minuteur
    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(draw()));
    timer->start(16); // Vise environ 60 FPS (1000ms / 16ms ≈ 62.5 FPS)
}

GameDisplay::~GameDisplay() {
    delete ui;
    delete game;
}

Game *GameDisplay::getGame() {
    return game;
}

int GameDisplay::getScore() {
    if (game) {
        return game->getGameScore(); // Get score from the game instance
    }
    return 0;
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
}

void GameDisplay::draw()
{
    QPainter painter(this);
    drawInterface(&painter);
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

