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
    // game->spawnSoldier(50, 50 + 90);
    // game->spawnSoldier(50, 50 + 140);
     game->spawnSoldier(50, 50 + 190);

    // Build the buildings (type, x, y, width, height)
    // game->build(SOLAR, 200, 200, 30, 30);
    // game->build(EXTRACTOR, 200, 300, 40, 40);
     game->build(CANNON, 50, 50, 40, 40);
    // game->build(CANNON, 300, 150, 40, 40);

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




void GameDisplay::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    drawGround(&painter);
    drawBuildings(&painter);
    drawInterface(&painter);

    // Image qui suit la souris pendant le drag
    if (isDragging && !draggedPixmap.isNull()) {
        QPoint mousePos = mapFromGlobal(QCursor::pos());

        QPoint drawPos = mousePos - QPoint(draggedPixmap.width() / 2, draggedPixmap.height() / 2);

        painter.drawPixmap(drawPos, draggedPixmap);
    }
    drawEnemy(&painter);
    drawProjectiles(&painter);
}

void GameDisplay::draw()
{

    //paintEvent(nullptr);
    updateInterfaceText();

}

void GameDisplay::drawGround(QPainter *painter)
{
    QColor marsColor(201, 97, 42);
    painter->setBrush(marsColor);
    painter->setPen(Qt::NoPen);

    int groundHeight = 720;
    painter->drawRect(0, height() - groundHeight, width(), groundHeight);
}

void GameDisplay::updateInterfaceText()
{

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


void GameDisplay::initializeBuildingIcons()
{
    if (!buildingIcons.isEmpty()) return;

    QStringList imagePaths = {
        ":/images/batiments/canon.png",
        ":/images/batiments/panneau_solaire.png",
        ":/images/batiments/extracteur.png"
    };
    QStringList types = { "CANNON", "SOLAR", "EXTRACTOR" };

    for (int i = 0; i < imagePaths.size(); i++) {
        QPixmap img(imagePaths[i]);
        if (img.isNull()) {
            qDebug() << "Erreur chargement image :" << imagePaths[i];
        }
        buildingIcons.append({ QRect(), img, types[i] });
    }
}


void GameDisplay::drawInterface(QPainter *painter)
{
    int rectWidth = 400;
    int rectHeight = 80;
    int startx = (width() - rectWidth) / 2;
    int y = height() - rectHeight - 20;

    // Fond semi-transparent
    painter->setBrush(QColor(217, 217, 217, 128));
    painter->setPen(Qt::NoPen);
    painter->drawRect(startx, y, rectWidth, rectHeight);

    // Initialiser les icônes si nécessaire
    if (buildingIcons.isEmpty()) {
        initializeBuildingIcons();
    }

    // Mettre à jour les positions des icônes
    int iconSize = 50;
    int spacing = 70;
    int totalWidth = buildingIcons.size() * iconSize + (buildingIcons.size() - 1) * (spacing - iconSize);
    int tempStartX = startx + (rectWidth - totalWidth) / 2;

    for (int i = 0; i < buildingIcons.size(); i++) {
        buildingIcons[i].zone = QRect(tempStartX, y + 15, iconSize, iconSize);
        tempStartX += spacing;
    }

    // Contours des zones d'icônes
    painter->setPen(Qt::black);
    for (const BuildingIcon &icon : buildingIcons) {
        painter->drawRect(icon.zone);
    }

    // Affichage des images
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

            QPoint iconCenter = icon.zone.center();
            dragOffset = event->pos() - iconCenter;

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

        bool success = game->build(CANNON, dropPos.x(), dropPos.y(), 40, 40);

        if (!success) {
            qDebug() << "Impossible de placer le bâtiment à la position ("
                     << dropPos.x() << ", " << dropPos.y() << ")";
        }
        qDebug() <<"batiment placée"<<game->getObstacles()->size();
        update();
    }
}




void GameDisplay::drawBuildings(QPainter *painter)
{
    if (!game || !painter)
        return;

    std::vector<Obstacle*> *obstacles = game->getObstacles();

    for (Obstacle* obstacle : *obstacles)
    {
        int x = obstacle->getX();
        int y = obstacle->getY();
        int w = obstacle->getWidth();
        int h = obstacle->getHeight();

        QString path = "";
        if(Building *b = dynamic_cast<Building *>(obstacle))
        {

            if(b->getType()==CANNON)
            {
                path = ":/images/batiments/canon.png";
            }
            else if(b->getType()==SOLAR)
            {
                path =":/images/batiments/panneau_solaire.png";
            }
            else if(b->getType()==EXTRACTOR)
            {
                path = ":/images/batiments/extracteur.png";
            }
            else
            {
                path = ":/images/batiments/texturebug.png";
            }

            // qDebug()<<b->getType();
        }

        QPixmap buildingImg(path);
        if (!buildingImg.isNull())
        {
            QPixmap scaled = buildingImg.scaled(w, h, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            painter->drawPixmap(x, y, scaled);
        }
        else
        {
            //dessine un carré si image manquante
            painter->setBrush(Qt::blue);
            painter->drawRect(x, y, w, h);
        }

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
