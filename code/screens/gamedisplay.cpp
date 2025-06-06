#include "gamedisplay.h"
#include "qevent.h"
#include "ui_gamedisplay.h"
#include "buildings/obstacle.h"     // For Obstacle* type and its getters (getX, getY, etc.)

GameDisplay::GameDisplay(QWidget* parent): QWidget(parent), ui(new Ui::GameDisplay) {
    ui->setupUi(this);
    game = new Game();

    timer = new QTimer(this);
    timer->setInterval(16); // ~60fps

    connect(timer, SIGNAL(timeout()), this, SLOT(draw()));
    connect(game, SIGNAL(playerWon()), parent, SLOT(goToVictory()));
    connect(game, SIGNAL(playerLost()), parent, SLOT(goToGameOver()));
    connect(game, SIGNAL(gameStarted()), this, SLOT(init()));

    setMouseTracking(true); // IMPORTANT pour mouseMoveEvent même sans clic
}

GameDisplay::~GameDisplay() {
    delete ui;
    delete game;
    delete timer;
}

void GameDisplay::init() {
    // =====================================================================
    // PROGRAMME DE TEST !!!
    // =====================================================================

    // Spawn a soldier via the Game class instance
    game->spawnEnemies(SOLDIER,3);

    // Build the buildings (type, x, y, width, height)
    game->build(SOLAR, 200, 200, 30, 30);
    game->build(EXTRACTOR, 200, 300, 40, 40);
    game->build(ROCKET, 400, 400, 100, 100);
    //game->build(CANNON, 50, 50, 40, 40);

    /*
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
*/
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
    drawEnemy(&painter);
    drawProjectiles(&painter);
    drawInterface(&painter);

    // Image qui suit la souris pendant le drag
    if (isDragging && !draggedPixmap.isNull()) {
        QPoint mousePos = mapFromGlobal(QCursor::pos());

        QPoint drawPos = mousePos - QPoint(draggedPixmap.width() / 2, draggedPixmap.height() / 2);

        painter.drawPixmap(drawPos, draggedPixmap);
    }
}

void GameDisplay::draw() {
    update();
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
    ui->label_nextwave->setText(QString::number(game->getWaveCountdown()));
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
            BuildingType typetmp;
            if(icon.type == "CANNON")
            {
                typetmp = CANNON;
            }
            else if(icon.type == "SOLAR")
            {
                typetmp = SOLAR;
            }
            else if(icon.type == "EXTRACTOR")
            {
                typetmp = EXTRACTOR;
            }


            draggedType = typetmp;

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
        // update();  // Redessine pendant le déplacement
    }
}

void GameDisplay::mouseReleaseEvent(QMouseEvent *event)
{
    if (isDragging) {
        isDragging = false;
        QPoint dropPos = event->pos();
        bool success;
        switch(draggedType){
        // case SPADEFLOOR:
        //     success = game->build(CANNON, dropPos.x(), dropPos.y(), 40, 40);
        //     break;
        // case SHOCKWAVEGRENADELAUNCHER:
        //     success = game->build(CANNON, dropPos.x(), dropPos.y(), 40, 40);
        //     break;
        // case FLAMETHROWER:
        //     success = game->build(CANNON, dropPos.x(), dropPos.y(), 40, 40);
        //     break;
        // case ROCKETLAUNCHER:
        //     success = game->build(CANNON, dropPos.x(), dropPos.y(), 40, 40);
        //     break;
        // case GIGALASER:
        //     success = game->build(CANNON, dropPos.x(), dropPos.y(), 40, 40);
        //     break;
        // case TESLA:
        //     success = game->build(CANNON, dropPos.x(), dropPos.y(), 40, 40);
        //     break;
        // case MINIGUN:
        //     success = game->build(CANNON, dropPos.x(), dropPos.y(), 40, 40);
        //     break;
        case ROCKET:
            success = game->build(ROCKET, dropPos.x(), dropPos.y(), 40, 40);
            break;
        // case WALL:
        //     success = game->build(CANNON, dropPos.x(), dropPos.y(), 40, 40);
        //     break;
        case SOLAR:
            success = game->build(SOLAR, dropPos.x(), dropPos.y(), 40, 40);
            break;
        case EXTRACTOR:
            success = game->build(EXTRACTOR, dropPos.x(), dropPos.y(), 40, 40);
            break;
        case CANNON:
            success = game->build(CANNON, dropPos.x(), dropPos.y(), 40, 40);
            break;
        }




        if (!success) {
            qDebug() << "Impossible de placer le bâtiment à la position ("
                     << dropPos.x() << ", " << dropPos.y() << ")";
        }
        //qDebug() <<"batiment placée"<<game->getObstacles()->size();
        // update();
    }
}




void GameDisplay::drawBuildings(QPainter *painter)
{
    if (!game || !painter)
        return;

    std::vector<Obstacle*> *obstacles = game->getObstacles();
    for (Obstacle* obstacle : *obstacles)
    {
        if (!obstacle) continue; // Sécurité
        //qDebug() << "drawBuildings - Dessin de l'obstacle à x:" << obstacle->getX() << "y:" << obstacle->getY();
        if(!dynamic_cast<Building*>(obstacle)->isBroken())
        {

                Rocket* rocket_ptr = dynamic_cast<Rocket*>(obstacle);     // Essaie de caster en Rocket
                SolarPanel* solar_ptr = dynamic_cast<SolarPanel*>(obstacle);         // Essaie de caster en Solar
                Extractor* extractor_ptr = dynamic_cast<Extractor*>(obstacle); // Essaie de caster en Extractor

                QString path = "";
                if (rocket_ptr)
                {
                    path =":/images/batiments/fusee.png";
                } else if (solar_ptr)
                {
                    path =":/images/batiments/panneau_solaire.png";
                } else if (extractor_ptr)
                {
                    path = ":/images/batiments/extracteur.png";
                }
                else {
                    path = ":/images/batiments/canon.png";
                }
                QPixmap buildingImg(path);
                if (!buildingImg.isNull())
                {
                    painter->save();

                    qreal centerX = obstacle->getX() + obstacle->getWidth() / 2.0;
                    qreal centerY = obstacle->getY() + obstacle->getHeight() / 2.0;

                    Weapon* weapon_ptr = dynamic_cast<Weapon*>(obstacle);
                    if (weapon_ptr)
                    {
                        switch (dynamic_cast<Weapon*>(obstacle)->getOrientation()) {
                        case UP:

                            break;
                        case RIGHT:
                            painter->translate(centerX, centerY);
                            painter->rotate(90);
                            painter->translate(-centerX, -centerY);
                            break;
                        case DOWN:
                            painter->translate(centerX, centerY);
                            painter->rotate(180);
                            painter->translate(-centerX, -centerY);
                            break;
                        case LEFT:
                            painter->translate(centerX, centerY);
                            painter->rotate(270);
                            painter->translate(-centerX, -centerY);
                            break;
                        default:
                            break;
                        }
                    }


                    QPixmap scaled = buildingImg.scaled(obstacle->getWidth(), obstacle->getHeight(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
                    painter->setBrush(QColor(0, 0, 0, 128));
                    painter->drawRect(obstacle->getX(), obstacle->getY(), obstacle->getWidth(), obstacle->getHeight());
                    painter->drawPixmap(obstacle->getX(), obstacle->getY(), scaled);

                    painter->restore();
                    painter->save();

                    if (dynamic_cast<Building*>(obstacle)->isDisabled() )
                    {


                        painter->setPen(Qt::white); // Set the color of the "!"
                        painter->setFont(QFont("Arial", 24, QFont::Bold)); // Set font and size for "!"
                        // Center the "!" over the obstacle
                        QRectF textRect(obstacle->getX(), obstacle->getY(), obstacle->getWidth(), obstacle->getHeight());
                        painter->drawText(textRect, Qt::AlignCenter, "!");
                    }


                }
                else
                {
                    //dessine un carré si image manquante
                    painter->setBrush(Qt::blue);
                    painter->drawRect(obstacle->getX(), obstacle->getY(), obstacle->getWidth(), obstacle->getHeight());
                }    
                painter->restore();
        }
    }
}


void GameDisplay::drawProjectiles(QPainter *painter)
{
    if (!game || !painter)
        return;

    std::vector<Projectile*> *projectiles = game->getProjectiles();
    //qDebug() << "drawProjectiles - Nombre de projectiles:" << projectiles->size(); // Combien d'objets ?

    for (Projectile* projectile : *projectiles)
    {
        if (!projectile) continue; // Sécurité

        // Ne dessine que les projectiles qui n'ont pas encore touché
        if (!projectile->hasTouched()) {
            //qDebug() << "drawProjectiles - Dessin du projectile à x:" << projectile->getX() << "y:" << projectile->getY();

            // Ici, vous pouvez ajouter des dynamic_cast pour différents types de projectiles
            // Par exemple, si vous aviez une classe "Laser" ou "Missile"
            Bullet* bullet_ptr = dynamic_cast<Bullet*>(projectile);

            if (bullet_ptr) {
                // C'est une balle, dessinons-la en vert
                painter->setPen(Qt::darkGreen);
                painter->setBrush(Qt::green);
            }
            // else if (Laser* laser_ptr = dynamic_cast<Laser*>(projectile)) {
            //     // C'est un laser, dessinons-le en rouge
            //     painter->setPen(Qt::darkRed);
            //     painter->setBrush(Qt::red);
            // }
            else {
                // Type de projectile par défaut
                painter->setPen(Qt::darkMagenta);
                painter->setBrush(Qt::magenta);
            }

            QRect rect(projectile->getX(), projectile->getY(),
                       projectile->getWidth(), projectile->getHeight());
            painter->drawRect(rect);
        } else {
            //qDebug() << "drawProjectiles - Projectile a touché, ne sera pas dessiné. x:" << projectile->getX() << "y:" << projectile->getY();
        }
    }
}

void GameDisplay::drawEnemy(QPainter *painter)
{
    if (!game || !painter)
        return;

    std::vector<Enemy*> *enemies = game->getEnemies();

    painter->setPen(Qt::darkRed);
    painter->setBrush(Qt::red);

    for (Enemy* enemy: *enemies)
    {
        if (!enemy->isDead())
        {
            if(!enemy->getIsAtk())
            {
                QPixmap buildingImg(":/images/ennemie/soldat.png");
                if (!buildingImg.isNull())
                {
                    QPixmap scaled = buildingImg.scaled(enemy->getW(), enemy->getH(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
                    painter->drawPixmap(enemy->getX(), enemy->getY(), scaled);
                }
                else
                {
                    //dessine un carré si image manquante
                    painter->setBrush(Qt::red);
                    painter->drawRect(enemy->getX(), enemy->getY(), enemy->getW(), enemy->getH());
                }
            }
            else
            {
                // animation enemy qui tape
                painter->setBrush(Qt::red);
                painter->drawRect(enemy->getX(), enemy->getY(), enemy->getW(), enemy->getH());
            }
        }




    }
}
