#include "gamedisplay.h"
#include "ui_gamedisplay.h"

GameDisplay::GameDisplay(QWidget* parent): QWidget(parent), ui(new Ui::GameDisplay) {
    ui->setupUi(this);

    game = new Game();

    connect(game, SIGNAL(playerWon()), parent, SLOT(goToVictory()));
    connect(game, SIGNAL(playerLost()), parent, SLOT(goToGameOver()));


    // On crée une instance de notre soldat
    //m_soldier = new Soldier(400, 300); // Position initiale au centre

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
    return 69;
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
    game->getMaxEnergy();
    ui->label_elec->setText(QString::number(game->getAvailableEnergy())+"/"+QString::number(game->getMaxEnergy()));
    qDebug()<<game->getAvailableEnergy();
    ui->label_mat->setText(QString::number(game->getCurrentMatter()));
}
