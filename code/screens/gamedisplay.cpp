#include "gamedisplay.h"
#include "qevent.h"
#include "ui_gamedisplay.h"
#include "buildings/obstacle.h"     // For Obstacle* type and its getters (getX, getY, etc.)

GameDisplay::GameDisplay(QWidget* parent): QWidget(parent), ui(new Ui::GameDisplay) {
    ui->setupUi(this);
    game = new Game();

    // =====================================================================
    // PROGRAMME DE TEST !!!
    // =====================================================================

    // Spawn a soldier via the Game class instance
    game->spawnSoldier(50, 50 + 90);
    game->spawnSoldier(50, 50 + 140);
    game->spawnSoldier(50, 50 + 190);

    // Build the buildings (type, x, y, width, height)
    game->build(SOLAR, 200, 200, 30, 30);
    game->build(EXTRACTOR, 200, 300, 40, 40);
    game->build(CANNON, 50, 50, 40, 40);
    //game->build(CANNON, 300, 150, 40, 40);

    std::vector<Enemy *> *g = game->getEnemies();
    std::vector<Obstacle *> *h = game->getObstacles();
    std::vector<Weapon*> weapons;

    for (Obstacle* obs : *h) {
        if (Weapon* w = dynamic_cast<Weapon*>(obs)) {
            weapons.push_back(w);
        }
    }
    weapons[0]->setRange(10000);
    weapons[0]->setTarget((*g)[0]);

    timer = new QTimer(this);
    timer->setInterval(20); // ~60fps

    connect(timer, SIGNAL(timeout()), this, SLOT(draw()));
    connect(game, SIGNAL(playerWon()), parent, SLOT(goToVictory()));
    connect(game, SIGNAL(playerLost()), parent, SLOT(goToGameOver()));

    setMouseTracking(true); // IMPORTANT pour mouseMoveEvent même sans clic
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

<<<<<<< HEAD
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

=======
>>>>>>> simon
void GameDisplay::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    drawGround(&painter);
    drawBuildings(&painter);
    drawInterface(&painter);

    // Image qui suit la souris pendant le drag
    if (isDragging && !draggedPixmap.isNull()) {
        QPoint pos = mapFromGlobal(QCursor::pos()) - dragOffset;
        painter.drawPixmap(pos, draggedPixmap);
    }
    drawEnemy(&painter);
    drawProjectiles(&painter);
}

void GameDisplay::draw()
{
<<<<<<< HEAD
    paintEvent(nullptr);
=======
    updateInterfaceText();
>>>>>>> simon
    /*
    QPainter painter(this);
    drawInterface(&painter);
    drawBuildings(&painter);
    drawProjectiles(&painter);
    */
}

void GameDisplay::drawGround(QPainter *painter)
{
    QColor marsColor(201, 97, 42);
    painter->setBrush(marsColor);
    painter->setPen(Qt::NoPen);

    int groundHeight = 720; // Ajuste si besoin
    painter->drawRect(0, height() - groundHeight, width(), groundHeight);
}

void GameDisplay::updateInterfaceText()
{
<<<<<<< HEAD
    //
=======
>>>>>>> simon
    ui->label_elec->setText(QString::number(game->getAvailableEnergy())+"/"+QString::number(game->getMaxEnergy()));
    ui->label_mat->setText(QString::number(game->getCurrentMatter()));
    QString qstring;
    if(!game->isWaveComplete())
        qstring = "Attaque en cours!";
    else
        qstring = "L'attaque approche";
    ui->label_attack->setText(qstring);
    ui->label_nextwave->setText(QString::number(game->getWaveCountDown()));
    ui->label_wave->setText(QString::number(game->getWave().getWaveNumber()));
}

<<<<<<< HEAD
    // To ensure continuous updates visually if game logic changes:
    // You might want to call this->update() at the end of game->gameLoop()
    // or have game emit a signal that GameDisplay connects to, calling this->update().
    // For now, Qt's event loop and the timer in Game should handle repaints.
=======

void GameDisplay::drawInterface(QPainter *painter)
{
    int rectWidth = 400;
    int rectHeight = 80;

    int startx = (width() - rectWidth) / 2;
    int y = height() - rectHeight - 20;

    painter->setBrush(QColor(217, 217, 217, 128));
    painter->setPen(Qt::NoPen);
    painter->drawRect(startx, y, rectWidth, rectHeight);

    if (buildingIcons.isEmpty()) {
        int tempStartX = startx + 10;
        for (int i = 0; i < 3; i++) {
            QRect rect(tempStartX, y + 15, 50, 50);
            QString imagePath = QString(":/images/batiments/canon.png"); // test même image pour voir
            QPixmap img(imagePath);
            if (img.isNull()) {
                qDebug() << "Erreur chargement image :" << imagePath;
            }
            buildingIcons.append({ rect, img, "bat" + QString::number(i + 1) });
            tempStartX += 60; // 50 largeur + 10 marge
        }
    }

    // Dessiner un cadre autour de la zone d'icône (pour debug)
    for (const BuildingIcon &icon : buildingIcons) {
        painter->drawRect(icon.zone);
    }

    // Dessiner les icônes dans la zone
    painter->setPen(Qt::NoPen);
    for (const BuildingIcon &icon : buildingIcons) {
        QPixmap scaled = icon.image.scaled(icon.zone.size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
        painter->drawPixmap(icon.zone.topLeft(), scaled);
    }

}



void GameDisplay::mousePressEvent(QMouseEvent *event)
{
    for (const BuildingIcon &icon : buildingIcons) {
        if (icon.zone.contains(event->pos())) {
            isDragging = true;
            draggedPixmap = icon.image;
            dragOffset = event->pos() - icon.zone.topLeft();
            update();
            break;
        }
    }
}

void GameDisplay::mouseMoveEvent(QMouseEvent *event)
{
    if (isDragging) {
        update();  // Redessine pendant le déplacement
    }
}



void GameDisplay::mouseReleaseEvent(QMouseEvent *event)
{
    if (isDragging) {
        isDragging = false;
        QPoint dropPos = event->pos();

        // CORRECTION : Vérifier si le placement a réussi
        bool success = game->build(CANNON, dropPos.x(), dropPos.y(), 40, 40);

        if (!success) {
            // Optionnel : afficher un message d'erreur ou un feedback visuel
            qDebug() << "Impossible de placer le bâtiment à la position ("
                     << dropPos.x() << ", " << dropPos.y() << ")";
        }
        qDebug() <<"batiment placée"<<game->getObstacles()->size();
        update();
    }
}

>>>>>>> simon
void GameDisplay::drawBuildings(QPainter *painter)
{
    if (!game || !painter)
        return;

    std::vector<Obstacle*> *obstacles = game->getObstacles();

    painter->setPen(Qt::darkBlue);
    painter->setBrush(Qt::blue);

    for (Obstacle* obstacle : *obstacles)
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

    std::vector<Projectile*> *projectiles = game->getProjectile();

    painter->setPen(Qt::darkGreen);
    painter->setBrush(Qt::green);

    for (Projectile* projectile : *projectiles)
    {
        QRect rect(projectile->getX(), projectile->getY(),
                   projectile->getWidth(), projectile->getHeight());

        painter->drawRect(rect);
    }
}

void GameDisplay::drawEnemy(QPainter *painter)
{
    if (!game || !painter)
        return;

    std::vector<Enemy*> *enemies = game->getEnemies();

    painter->setPen(Qt::darkRed);
    painter->setBrush(Qt::red);

    for (Enemy* enemy : *enemies)
    {
        QRect rect(enemy->getX(), enemy->getY(),
                   enemy->getW(), enemy->getH());

        painter->drawRect(rect);
    }
}
