#include <QEvent>
#include "screens/gamedisplay.h"
// #include "enemies/kamikaze.h"
// #include "enemies/sapper.h"
// #include "enemies/scout.h"
// #include "enemies/tank.h"
// #include "enemies/jetpack.h"
// #include "enemies/ufo.h"
// #include "enemies/drone.h"
// #include "enemies/soldier.h"
// #include "enemies/kraken.h"
#include "enemies/general.h"
#include "enemies/robot.h"
#include "ui_gamedisplay.h"
#include "buildings/obstacle.h" // For Obstacle* type and its getters (getX, getY, etc.)
#include <QMessageBox>
#include "global.h"
#include "game.h"

QMap<BuildingType, BuildingInfo> buildingInformation;
void setbuildingInformation()
{
    for (int i = 0; i <= static_cast<int>(BuildingType::EXTRACTOR); ++i) {
        BuildingType type = static_cast<BuildingType>(i);
        Database d = *new Database();
        string tmptype;
        switch(type)
        {
        case CANNON:
            tmptype = "cannon";
            break;
        case SPADEFLOOR:
            tmptype = "spade_floor";
            break;
        case SHOCKWAVEGRENADELAUNCHER:
            tmptype = "shockwave_launcher";
            break;
        case FLAMETHROWER:
            tmptype = "flamethrower";
            break;
        case ROCKETLAUNCHER:
            tmptype = "rocket_launcher";
            break;
        case GIGALASER:
            tmptype = "gigalaser";
            break;
        case TESLA:
            tmptype = "tesla";
            break;
        case MINIGUN:
            tmptype = "minigun";
            break;
        case ROCKET:
            tmptype = "rocket";
            break;
        case WALL:
            tmptype = "wall";
            break;
        case SOLAR:
            tmptype = "solar_panel";
            break;
        case EXTRACTOR:
            tmptype = "extractor";
            break;
        default:
            tmptype = "???";
            break;
        }

        BuildingInfo info = d.getBuildingInfo(tmptype,1);
        buildingInformation[type] = info;
    }
}



QStringList imagePaths = {
    ":/images/batiments/canon.png",
    ":/images/batiments/panneau_solaire.png",
    ":/images/batiments/extracteur.png",
    ":/images/batiments/wall.png",
    ":/images/batiments/minigun.png",
    ":/images/batiments/rocketLauncher.png",
    ":/images/batiments/spadeFloor.png",
    ":/images/batiments/GigaLaser.png",
    ":/images/batiments/chockwave.png",
    ":/images/batiments/lance-flamme.png",
    ":/images/batiments/tesla.png",
};


// CoordinateSystem

CoordinateSystem::CoordinateSystem() {
    zoom = 1;
    offsetX = 0;
    offsetY = 0;
}

double CoordinateSystem::getZoom() {
    return zoom;
}

void CoordinateSystem::modifyZoom(double modifier) {
    zoom += modifier;
    if (zoom < 0.4) {
        zoom = 0.4;
    }
    else if (zoom > 8) {
        zoom = 8;
    }
}

void CoordinateSystem::modifyScrollX(int modifier) {
    offsetX += modifier * zoom;
}

void CoordinateSystem::modifyScrollY(int modifier) {
    offsetY += modifier * zoom;
}

double CoordinateSystem::screenToGameX(double x) {
    return (x + offsetX) / zoom;
}

double CoordinateSystem::screenToGameY(double y) {
    return (y + offsetY) / zoom;
}

double CoordinateSystem::screenToGameLength(double length) {
    return length / zoom;
}

double CoordinateSystem::gameToScreenX(double x) {
    return x * zoom - offsetX;
}

double CoordinateSystem::gameToScreenY(double y) {
    return y * zoom - offsetY;
}

double CoordinateSystem::gameToScreenLength(double length) {
    return length * zoom;
}

int CoordinateSystem::gameSnapToGridX(double x) {
    // Snap game coordinate x to the nearest GRID_SIZE multiple
    return static_cast<int>(std::round(x / GRID_SIZE) * GRID_SIZE);
}

int CoordinateSystem::gameSnapToGridY(double y) {
    // Snap game coordinate y to the nearest GRID_SIZE multiple
    return static_cast<int>(std::round(y / GRID_SIZE) * GRID_SIZE);
}

double CoordinateSystem::screenSnapToGridX(double x) {
    // Convert screen x to game, snap, then convert back to screen
    double gameX = screenToGameX(x);
    int snappedGameX = gameSnapToGridX(gameX);
    return gameToScreenX(snappedGameX);
}

double CoordinateSystem::screenSnapToGridY(double y) {
    double gameY = screenToGameY(y);
    int snappedGameY = gameSnapToGridY(gameY);
    return gameToScreenY(snappedGameY);
}


// GameDisplay

GameDisplay::GameDisplay(QWidget* parent): QWidget(parent), ui(new Ui::GameDisplay) {
    ui->setupUi(this);
    game = new Game();
    theInterfaceBuilding = new interfaceBuilding;
    timer = new QTimer(this);
    timer->setInterval(16); // ~60fps

    setbuildingInformation();

    connect(timer, SIGNAL(timeout()), this, SLOT(draw()));
    connect(game, SIGNAL(playerWon()), parent, SLOT(goToVictory()));
    connect(game, SIGNAL(playerLost()), parent, SLOT(goToGameOver()));
    connect(game, SIGNAL(gameStarted()), this, SLOT(init()));
    connect(this, SIGNAL(requestGoToHome()),parent, SLOT(goToHome()));

    setMouseTracking(true); // IMPORTANT pour mouseMoveEvent même sans clic

}

GameDisplay::~GameDisplay() {
    delete ui;
    delete game;
    delete timer;
    delete theInterfaceBuilding;
}

void GameDisplay::init()
{
    theInterfaceBuilding->target=nullptr;
    game->build(ROCKET, 400, 400);
    // =====================================================================
    // PROGRAMME DE TEST !!!
    // =====================================================================

    // Spawn a soldier via the Game class instance
    //game->spawnEnemies(SOLDIER, 3);

    // Build the buildings (type, x, y, width, height)
    game->build(SOLAR, 200, 200);
    game->build(EXTRACTOR, 200, 300);

    //game->build(CANNON, 50, 50);
    game->spawnEnemies(SOLDIER,2);



    // game->spawnEnemies(SCOUT,2);  // fonctionne encore mais attaque plus
    // game->spawnEnemies(KAMIKAZE,3);  // rayon d'explosion a revoir
    // game->spawnEnemies(SAPPER, 2); // faire glissement sur colisions
    // game->spawnEnemies(TANK,1); // fonctionne encore
    // game->spawnEnemies(UFO,1);  // attaque les canon si tu les pose apres
    // game->spawnEnemies(JETPACK, 2); // fonctionne encore
    // game->spawnEnemies(DRONE, 1); // foonctionne pour linstant
    // game->spawnEnemies(GENERAL,1); // fonctionne  avec heal
    // game->spawnEnemies(KRAKEN, 1);
    // game->spawnEnemies(ROBOT,1);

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


vector<BuildingType> WeaponTypes = {
    CANNON,
    SHOCKWAVEGRENADELAUNCHER,
    FLAMETHROWER,
    ROCKETLAUNCHER,
    GIGALASER,
    TESLA,
    MINIGUN,
};

int cpt = 0;
QString lastmsg = "";
void GameDisplay::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    drawGround(&painter);
    drawGrid(&painter);
    drawBuildings(&painter);
    drawEnemy(&painter);
    drawProjectiles(&painter);
    drawInterfaceBuilding(&painter);



    // Image qui suit la souris pendant le drag
    if (isDragging && !draggedPixmap.isNull()) {
        QPixmap toDraw = draggedPixmap.scaled(
            co.gameToScreenLength(draggedPixmap.width()),
            co.gameToScreenLength(draggedPixmap.height())
            );

        QPoint mousePos = mapFromGlobal(QCursor::pos());
        double snapXcenter = co.screenSnapToGridX(mousePos.x());
        double snapYcenter = co.screenSnapToGridY(mousePos.y());

        int rectW = toDraw.width();
        int rectH = toDraw.height();

        // Cas particulier du GIGALASER
        if (draggedType == GIGALASER) {
            rectW = co.gameToScreenLength(3 * 20);  // 3 cases
            rectH = co.gameToScreenLength(4 * 20);  // 4 cases

            // Si l'orientation change l'axe, on swap largeur/hauteur
            if (orientation == RIGHT || orientation == LEFT) {
                std::swap(rectW, rectH);
            }
        }

        // Calcule des coordonnées pour centrer l’image
        double snapX = snapXcenter - rectW / 2.0;
        double snapY = snapYcenter - rectH / 2.0;


        int initialBuildingWidthGame = buildingInformation[draggedType].width;
        int initialBuildingHeightGame = buildingInformation[draggedType].height;
        int effectiveDisplayW = co.gameToScreenLength(initialBuildingWidthGame);
        int effectiveDisplayH = co.gameToScreenLength(initialBuildingHeightGame);
        if (draggedType == GIGALASER && (orientation == LEFT || orientation == RIGHT)) {
            int temp = effectiveDisplayW;
            effectiveDisplayW = effectiveDisplayH;
            effectiveDisplayH = temp;
        }

        // --- Affichage de la zone de tir ---
        if (::find(WeaponTypes.begin(), WeaponTypes.end(), draggedType) != WeaponTypes.end())
        {
            int atkRange = co.gameToScreenLength(buildingInformation[draggedType].atk_range);
            QPointF center(snapXcenter, snapYcenter);
            qDebug()<<"witdh"<<buildingInformation[draggedType].width<<"\n height"<<buildingInformation[draggedType].height<<"\n x"<<snapX<<"\n y"<<snapY;

            int originalBuildingWidthGame = buildingInformation[draggedType].width;
            int originalBuildingHeightGame = buildingInformation[draggedType].height;
            int effectiveBuildingWidthScreen = co.gameToScreenLength(originalBuildingWidthGame);
            int effectiveBuildingHeightScreen = co.gameToScreenLength(originalBuildingHeightGame);


            if (draggedType == GIGALASER && (orientation == LEFT || orientation == RIGHT))
            {
                std::swap(effectiveBuildingWidthScreen, effectiveBuildingHeightScreen);
            }

            if (draggedType == GIGALASER) {

                int beamThicknessScreen = co.gameToScreenLength(60);
                int atkRangeScreen = co.gameToScreenLength(200);

                int rectX = 0, rectY = 0, rectW = 0, rectH = 0;


                switch (orientation) {
                case UP:
                    rectX = snapXcenter - beamThicknessScreen / 2;
                    rectY = snapYcenter - effectiveBuildingHeightScreen / 2 - atkRangeScreen;
                    rectW = beamThicknessScreen;
                    rectH = atkRangeScreen;
                    break;
                case RIGHT:
                    rectX = snapXcenter + effectiveBuildingWidthScreen / 2;
                    rectY = snapYcenter - beamThicknessScreen / 2;
                    rectW = atkRangeScreen;
                    rectH = beamThicknessScreen;
                    break;
                case DOWN:
                    rectX = snapXcenter - beamThicknessScreen / 2;
                    rectY = snapYcenter + effectiveBuildingHeightScreen / 2;
                    rectW = beamThicknessScreen;
                    rectH = atkRangeScreen;
                    break;
                case LEFT:
                    rectX = snapXcenter - effectiveBuildingWidthScreen / 2 - atkRangeScreen;
                    rectY = snapYcenter - beamThicknessScreen / 2;
                    rectW = atkRangeScreen;
                    rectH = beamThicknessScreen;
                    break;
                }
                painter.setBrush(QColor(0, 0, 255, 25));
                painter.setPen(QPen(QColor(0, 0, 255, 25), 2));
                painter.drawRect(rectX, rectY, rectW, rectH);
            }

            else if (buildingInformation[draggedType].atk_angle == 360) {
                QRectF circleRect(center.x() - atkRange, center.y() - atkRange,
                                  atkRange * 2, atkRange * 2);
                painter.save();
                painter.setBrush(QColor(0, 0, 255, 25));
                painter.setPen(QPen(QColor(0, 0, 255, 25), 2));
                painter.drawEllipse(circleRect);
                painter.restore();
            }
            else if (buildingInformation[draggedType].atk_angle != 0) {
                QRectF arcRect(center.x() - atkRange, center.y() - atkRange,
                               atkRange * 2, atkRange * 2);
                int startAngle = 0, atkAngle2 = buildingInformation[draggedType].atk_angle / 2;

                switch (orientation) {
                case UP:
                    startAngle = (90 - atkAngle2) * 16; break;
                case RIGHT:
                    startAngle = (360 - atkAngle2) * 16; break;
                case DOWN:
                    startAngle = (270 - atkAngle2) * 16; break;
                case LEFT:
                    startAngle = (180 - atkAngle2) * 16; break;
                }

                int spanAngle = buildingInformation[draggedType].atk_angle * 16;
                painter.save();
                painter.setBrush(QColor(0, 0, 255, 25));
                painter.setPen(QPen(QColor(0, 0, 255, 25), 2));
                painter.drawPie(arcRect, startAngle, spanAngle);
                painter.restore();
            }
        }

        // --- Affichage du bâtiment à poser ---
        painter.save();
        painter.translate(snapXcenter, snapYcenter);
        painter.rotate(orientation * 90);
        painter.translate(-snapXcenter, -snapYcenter);
        painter.drawPixmap(snapX, snapY, rectW, rectH,draggedPixmap);
        painter.setBrush(QColor(0, 0, 0, 128));
        painter.drawRect(snapX, snapY, rectW, rectH);
        painter.restore();
    }

    drawInterface(&painter);
    if(msg != lastmsg)
    {
        cpt = 0;
        lastmsg =msg;
    }
    if(msg != "")
    {
        painter.setPen(Qt::white);
        painter.setFont(QFont("Arial", 12, QFont::Bold));
        QFontMetrics metrics(painter.font());
        int textWidth = metrics.horizontalAdvance(msg);
        int textHeight = metrics.height();

        int x = (width() - textWidth) / 2;
        int y = 570;

        QRect textRect(x, y, textWidth, textHeight);
        painter.drawText(textRect, Qt::AlignCenter, msg);

        cpt++;
        if(cpt >= 100)
        {
            msg = "";
            cpt = 0;
        }
    }

    if (isHoveringIcon) {
        drawInformationsBuilding(&painter, hoveredBuildingType, hoveredIconZone);
    }
}

void GameDisplay::setmsg(QString m)
{
    msg = m;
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

void GameDisplay::drawGrid(QPainter *painter)
{

    painter->setPen(QPen(QColor(100, 100, 100, 50), 1)); // Grille grise transparente
    
    // Calculer les limites visibles de la grille
    int startX = co.gameSnapToGridX(co.screenToGameX(0));
    int endX = co.gameSnapToGridX(co.screenToGameX(width())) + GRID_SIZE;
    int startY = co.gameSnapToGridY(co.screenToGameY(0));
    int endY = co.gameSnapToGridY(co.screenToGameY(height())) + GRID_SIZE;
    
    // Dessiner les lignes verticales
    for (int x = startX; x <= endX; x += GRID_SIZE) {
        int screenX = co.gameToScreenX(x);
        painter->drawLine(screenX, 0, screenX, height());
    }
    
    // Dessiner les lignes horizontales
    for (int y = startY; y <= endY; y += GRID_SIZE) {
        int screenY = co.gameToScreenY(y);
        painter->drawLine(0, screenY, width(), screenY);
    }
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
    ui->label_score->setText("score : "+QString::number(game->getGameScore()));
}

void GameDisplay::initializeBuildingIcons()
{
    if (!buildingIcons.isEmpty()) return;

    std::vector<BuildingType> types = {CANNON, SOLAR, EXTRACTOR, WALL, MINIGUN, ROCKETLAUNCHER, SPADEFLOOR, GIGALASER,SHOCKWAVEGRENADELAUNCHER,FLAMETHROWER,TESLA};

    for (int i = 0; i < imagePaths.size(); i++) {
        QPixmap img = getCachedPixmap(imagePaths[i]);
        if (img.isNull()) {
            qDebug() << "Erreur chargement image :" << imagePaths[i];
        }
        buildingIcons.append({QRect(), img, types[i]});
    }
}

void GameDisplay::drawInterface(QPainter *painter)
{
    barHeight = 80;
    int marginBottom = 20;
    int iconSize = 50;
    barWidth = imagePaths.size()*iconSize + 20 + 5*imagePaths.size();
    y = height() - barHeight - marginBottom;
    x = width()/2 - barWidth/2;

    // Fond semi-transparent pleine largeur
    painter->setBrush(QColor(217, 217, 217, 128));
    painter->setPen(Qt::NoPen);
    painter->drawRect(x, y, barWidth, barHeight);

    // Initialiser les icônes si nécessaire
    if (buildingIcons.isEmpty()) {
        initializeBuildingIcons();
    }

    int iconCount = buildingIcons.size();
    if (iconCount == 0) return;

    // Calcul de l'espacement automatique
    int spacing = barWidth / iconCount;
    spacing = std::min(spacing, iconSize + 20); // limite l'écart s'il y a peu d'icônes
    int startX = x + 5;

    // Mise à jour des zones et affichage
    for (int i = 0; i < iconCount; ++i) {
        int iconX = startX + i * spacing;
        QRect iconZone(iconX, y + (barHeight - iconSize) / 2, iconSize, iconSize);
        buildingIcons[i].zone = iconZone;
    }

    // Contours des icônes
    painter->setPen(Qt::black);
    for (const BuildingIcon &icon : buildingIcons) {
        painter->drawRect(icon.zone);
    }

    // Dessin des images
    painter->setPen(Qt::NoPen);
    for (const BuildingIcon &icon : buildingIcons)
    {
        QPixmap scaled = icon.image.scaled(icon.zone.size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
        QPoint topLeft = icon.zone.topLeft();
        QSize size = scaled.size();
        QPoint offset((icon.zone.width() - size.width()) / 2, (icon.zone.height() - size.height()) / 2);
        painter->drawPixmap(topLeft + offset, scaled);
    }
}

void GameDisplay::drawInterfaceBuilding(QPainter *painter)
{
    if (theInterfaceBuilding == nullptr) {
        return;
    }
    Building* buildingTarget = dynamic_cast<Building*>(theInterfaceBuilding->target);
    if (buildingTarget == nullptr || buildingTarget->isBroken()) {
        getInterfaceBuilding()->target = nullptr;
        return;
    }
    int targetX = co.gameToScreenX(buildingTarget->getX());
    int targetY = co.gameToScreenY(buildingTarget->getY());
    int targetW = co.gameToScreenLength(buildingTarget->getWidth());
    int targetH = co.gameToScreenLength(buildingTarget->getHeight());

    // Dessiner le cercle de portée d'attaque
    Weapon* weaponTarget = dynamic_cast<Weapon*>(buildingTarget);
    if (weaponTarget) {
        int atkRange = co.gameToScreenLength(weaponTarget->getAtkRange());
        QPointF center(targetX + targetW / 2.0, targetY + targetH / 2.0);
        if (weaponTarget->getAtkAngle() == 360) {
            QRectF circleRect(center.x() - atkRange, center.y() - atkRange,
                              atkRange * 2, atkRange * 2);

            painter->save();
            painter->setBrush(QColor(0, 0, 255, 35));
            painter->setPen(QPen(QColor(0, 0, 255, 35), 2));
            painter->drawEllipse(circleRect);
            painter->restore();
        }
        else if (weaponTarget->getAtkAngle() != 0) {
            // Zone du cercle complet
            QRectF arcRect(center.x() - atkRange, center.y() - atkRange,
                           atkRange * 2, atkRange * 2);
            // Définition de l'angle de départ
            int startAngle = 0, atkAngle2 = weaponTarget->getAtkAngle() / 2;

            switch (weaponTarget->getOrientation()) {
            case UP:
                startAngle = (90 - atkAngle2) * 16; // en seizièmes de degrés
                break;
            case RIGHT:
                startAngle = (360 - atkAngle2) * 16;
                break;
            case DOWN:
                startAngle = (270 - atkAngle2) * 16;
                break;
            case LEFT:
                startAngle = (180 - atkAngle2) * 16;
                break;
            default:
                break;
            }
            int spanAngle = weaponTarget->getAtkAngle() * 16;
            painter->save();
            painter->setBrush(QColor(0, 0, 255, 35)); // bleu transparent
            painter->setPen(QPen(QColor(0, 0, 255, 35), 2)); // bordure bleue
            painter->drawPie(arcRect, startAngle, spanAngle);
            painter->restore();
        }
        else
        {
            GigaLaser * gl = dynamic_cast<GigaLaser*>(weaponTarget);
            if (gl)
            {
                int addx = 0, addy = 0;

                int range = 200;
                int xRIGHT = 0;
                int yDOWN = 0;

                switch (weaponTarget->getOrientation())
                {
                case UP:
                    addx = 60;
                    addy = -range;
                    break;
                case RIGHT://
                    addx = range;
                    addy = 60;
                    xRIGHT=co.gameToScreenLength(80);
                    break;
                case DOWN:
                    addx = 60;
                    addy = range  ;
                    yDOWN=co.gameToScreenLength(80);
                    break;
                case LEFT:
                    addx = -range;
                    addy = 60;
                    break;
                }

                painter->setBrush(QColor(0, 0, 255, 35)); // bleu transparent
                painter->setPen(QPen(QColor(0, 0, 255, 35), 2)); // bordure bleue
                painter->drawRect(targetX + xRIGHT , targetY + yDOWN, co.gameToScreenLength(addx), co.gameToScreenLength(addy));
            }
        }

    }

    const int interfaceWidth = 150;
    const int interfaceHeight = 100;
    int interfaceX = targetX + (targetW - interfaceWidth) / 2;
    int interfaceY = targetY + targetH + 10;

    if (interfaceX < 0) {  // Empêche l'interface de sortir de l'écran à gauche
        interfaceX = 0;
    }
    else if (interfaceX + interfaceWidth > width()) {  // Empêche de dépasser à droite
        interfaceX = width() - interfaceWidth;
    }
    if (interfaceY < 0) {
        interfaceY = 0;
    }
    else if (interfaceY + interfaceHeight > height() || (weaponTarget && weaponTarget->getOrientation() == DOWN)) {
        interfaceY = targetY - interfaceHeight - 10;
    }

    // Contraint la flèche à rester dans le rectangle de l’interface
    int arrowCenterX = std::clamp(targetX + targetW / 2, interfaceX + 10, interfaceX + interfaceWidth - 10);

    // Coordonnées du triangle
    QPointF arrowTop, arrowLeft, arrowRight;

    if (interfaceY + interfaceHeight <= targetY) {  // Si interface est affichée au-dessus du bâtiment
        // Flèche vers le bas (triangle inversé)
        arrowTop = QPointF(arrowCenterX, interfaceY + interfaceHeight + 10);
        arrowLeft = QPointF(arrowCenterX - 10, interfaceY + interfaceHeight);
        arrowRight = QPointF(arrowCenterX + 10, interfaceY + interfaceHeight);
    }
    else {
        // Flèche vers le haut (classique)
        arrowTop = QPointF(arrowCenterX, interfaceY - 10);
        arrowLeft = QPointF(arrowCenterX - 10, interfaceY);
        arrowRight = QPointF(arrowCenterX + 10, interfaceY);
    }

    QPolygonF arrow;
    arrow << arrowTop << arrowLeft << arrowRight;


    painter->setBrush(QColor(90, 90, 90, 90)); // même couleur que le fond du rectangle
    painter->setPen(Qt::NoPen);
    painter->drawPolygon(arrow);



    painter->setBrush(QColor(90, 90, 90, 90)); // Gris transparent
    painter->setPen(Qt::NoPen);
    painter->drawRect(interfaceX, interfaceY, interfaceWidth, interfaceHeight);



    const int textY = interfaceY + 10;
    const int barY = interfaceY + 40;
    const int barX = interfaceX + 25;
    const int barWidth = 100;
    const int barHeight = 10;

    BuildingType buildingName = buildingTarget->getType();
    int buildingLevel = buildingTarget->getLevel();
    QString name;
    switch (buildingName) {
    case CANNON:                    name = "Cannon";                        break;
    case SOLAR:                     name = "Solar Panel";                   break;
    case EXTRACTOR:                 name = "Extractor";                     break;
    case ROCKET:                    name = "Rocket";                        break;
    case WALL:                      name = "Wall";                          break;
    case MINIGUN:                   name = "Minigun";                       break;
    case TESLA:                     name = "Tesla";                         break;
    case GIGALASER:                 name = "Giga Laser";                    break;
    case ROCKETLAUNCHER:            name = "Rocket Launcher";               break;
    case FLAMETHROWER:              name = "Flamethrower";                  break;
    case SHOCKWAVEGRENADELAUNCHER:  name = "Shockwave Grenade Launcher";    break;
    case SPADEFLOOR:                name = "Spade Floor";                   break;
    default:                        name = "???";                           break;
    }

    painter->save();
    painter->setPen(Qt::white);
    painter->setFont(QFont("Arial", 10, QFont::Bold));
    painter->drawText(QRect(interfaceX, textY, interfaceWidth, 15), Qt::AlignCenter, name);

    switch (theInterfaceBuilding->getMousePointRect()) {
    case 0:
    {
        double healthRatio = static_cast<double>(buildingTarget->getHp()) / buildingTarget->getMaxHp();
        painter->drawText(QRect(interfaceX, textY + 15, interfaceWidth, 15), Qt::AlignCenter,theInterfaceBuilding->getText(0).arg( healthRatio*0.75*buildingTarget->getBuildingCost()   ));
        break;
    }
    case 1:
        painter->drawText(QRect(interfaceX, textY + 15, interfaceWidth, 15), Qt::AlignCenter,
                          theInterfaceBuilding->getText(1).arg(buildingTarget->getRepairCost()));
        break;
    case 2:
        painter->drawText(QRect(interfaceX, textY + 15, interfaceWidth, 15), Qt::AlignCenter,
                          theInterfaceBuilding->getText(2).arg(-buildingTarget->getEnergyConsumption()));
        break;
    case 3:
        painter->drawText(QRect(interfaceX, textY + 15, interfaceWidth, 15), Qt::AlignCenter,
                          theInterfaceBuilding->getText(3).arg(buildingTarget->getUpgradeCost()));
        break;
    default:
        painter->drawText(QRect(interfaceX, textY + 15, interfaceWidth, 15), Qt::AlignCenter,
                          QString("Level : %1").arg(buildingLevel));
        break;
    }
    painter->restore();

    double hp = buildingTarget->getHp();
    double maxHp = buildingTarget->getMaxHp();

    if (maxHp <= 0) return; // Sécurité contre division par 0

    double ratio = hp / maxHp;
    int greenWidth = static_cast<int>(ratio * barWidth);
    int redWidth = barWidth - greenWidth;

    painter->save();
    painter->setBrush(QColor(0, 255, 0));
    painter->drawRect(barX, barY, greenWidth, barHeight);
    painter->restore();

    painter->save();
    painter->setBrush(QColor(255, 0, 0));
    painter->drawRect(barX + greenWidth, barY, redWidth, barHeight);
    painter->restore();

    const int buttonSize = 25;
    const int buttonSpacing = 5;
    const int switchW = 51;
    const int switchH = 22;
    const int totalButtonsWidth = 3 * buttonSize + 2 * buttonSpacing + switchW;
    const int buttonsY = barY + barHeight + 10;
    const int buttonsX = interfaceX + (interfaceWidth - totalButtonsWidth) / 2;


    QString imagePaths[4];
    imagePaths[0] = ":/images/Delete.png";
    imagePaths[1] = ":/images/Repair.png";
    imagePaths[2] = (buildingTarget && buildingTarget->isDisabled()) ? ":/images/On.png" : ":/images/Off.png";
    imagePaths[3] = ":/images/Upgrade.png";

    for (int i = 0; i < 4; ++i) {
        int bx;
        QRect buttonRect;

        if (i == 2) {
            // switchStatus est un bouton rectangle
            bx = buttonsX + i * (buttonSize + buttonSpacing);
            buttonRect = QRect(bx, buttonsY, switchW, switchH);
        }
        else {
            bx = buttonsX + (i > 2 ? (i - 1) * (buttonSize + buttonSpacing) + switchW + buttonSpacing : i * (buttonSize + buttonSpacing));
            buttonRect = QRect(bx, buttonsY, buttonSize, buttonSize);
        }
        switch (i) {
        case 0: theInterfaceBuilding->setButtonDestroyRect(buttonRect);      break;
        case 1: theInterfaceBuilding->setButtonRepairRect(buttonRect);       break;
        case 2: theInterfaceBuilding->setButtonSwitchStatusRect(buttonRect); break;
        case 3: theInterfaceBuilding->setButtonUpgradeRect(buttonRect);      break;
        }
        QPixmap icon(imagePaths[i]);
        if (!icon.isNull()) {
            QPixmap scaled = icon.scaled(buttonRect.size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
            QPoint center = buttonRect.center() - QPoint(scaled.width()/2, scaled.height()/2);
            painter->drawPixmap(center, scaled);
        }
        else {
            painter->setBrush(Qt::red);
            painter->drawRect(buttonRect);
        }
    }
}

void GameDisplay::mousePressEvent(QMouseEvent *event)
{
    std::vector<Obstacle*> *obstacles = game->getObstacles();
    interfaceBuilding *aInterfaceBuilding = getInterfaceBuilding();


    // --- Boutons d'interface bâtiment ---
    if (aInterfaceBuilding->getButtonDestroyRect().contains(event->pos())) {
        Building* targetBuilding = dynamic_cast<Building*>(aInterfaceBuilding->target);
        if (targetBuilding && !targetBuilding->isBroken()) {
            game->addMatter(targetBuilding->getUserDestroyResources());
            resetInterfaceBuilding();
        }
        return;
    } else if (aInterfaceBuilding->getButtonRepairRect().contains(event->pos())) {
        Building* targetBuilding = dynamic_cast<Building*>(aInterfaceBuilding->target);
        if (targetBuilding && !targetBuilding->isBroken()) {
            targetBuilding->repair();
        }
        return;
    } else if (aInterfaceBuilding->getButtonSwitchStatusRect().contains(event->pos())) {
        Building* targetBuilding = dynamic_cast<Building*>(aInterfaceBuilding->target);
        if (targetBuilding && targetBuilding->isBroken()) {
            targetBuilding->setDisabledState(!targetBuilding->isDisabled());
        }
        return;
    } else if (aInterfaceBuilding->getButtonUpgradeRect().contains(event->pos())) {
        Building* targetBuilding = dynamic_cast<Building*>(aInterfaceBuilding->target);
        if (targetBuilding && targetBuilding->isBroken()) {
            targetBuilding->upgrade();
        }
        return;
    }

    // --- Clic sur un bâtiment existant ---
    for (Obstacle* obstacle : *obstacles) {
        Building* building = dynamic_cast<Building*>(obstacle);
        if (!building || building->isBroken())
            continue;

        QRect buildingRect(co.gameToScreenX(obstacle->getX()), co.gameToScreenY(obstacle->getY()),
                           co.gameToScreenLength(obstacle->getWidth()), co.gameToScreenLength(obstacle->getHeight()));

        if (buildingRect.contains(event->pos())) {
            if (getInterfaceBuilding()->target == obstacle) {
                getInterfaceBuilding()->target = nullptr;
            } else {
                getInterfaceBuilding()->target = building;
            }
            return;
        }
    }

    // --- Clic sur une icône de bâtiment ---
    for (const BuildingIcon &icon : buildingIcons) {
        if (icon.zone.contains(event->pos())) {

            // Si on a déjà ce bâtiment en main, annule le placement
            if (isDragging && draggedType == icon.type) {
                isDragging = false;
                draggedType = BuildingType::NONE;
                msg = "Le bâtiment a été enlevé de votre main";
                update();
                return;
            }
            msg = "Conseil : fais échapper pour annuler la sélection ou reclique sur l'icône";

            // Sinon, on commence à le porter
            isDragging = true;
            draggedType = icon.type;
            draggedPixmap = icon.image.scaled(
                buildingInformation[draggedType].width,
                buildingInformation[draggedType].height,
                Qt::KeepAspectRatio,
                Qt::SmoothTransformation
                );
            currentMousePos = event->pos();
            update();
            getInterfaceBuilding()->target = nullptr;
            return;
        }
    }

    // --- Pose du bâtiment ---
    if (isDragging) {
        QPoint dropPos = event->pos();
        bool success = false;
        QRect barRect(x, y, barWidth, barHeight);

        // Si clic sur la barre, on ignore le clic (ne rien faire)
        if (barRect.contains(event->pos()))
        {
            msg = "Il est impossible de poser sous la bar !";
            return;
        }
        if (draggedType == CANNON || draggedType == MINIGUN || draggedType == ROCKETLAUNCHER ||
            draggedType == SPADEFLOOR || draggedType == SHOCKWAVEGRENADELAUNCHER || draggedType == FLAMETHROWER) {

            success = game->build(
                draggedType,
                co.gameSnapToGridX(co.screenToGameX(dropPos.x() - co.gameToScreenLength(draggedPixmap.width()) / 2.0)),
                co.gameSnapToGridY(co.screenToGameY(dropPos.y() - co.gameToScreenLength(draggedPixmap.height()) / 2.0)),
                orientation
                );

        } else if (draggedType == GIGALASER) {

            double effectiveWidth = draggedPixmap.width();
            double effectiveHeight = draggedPixmap.height();
            effectiveWidth = draggedPixmap.height();
            effectiveHeight = draggedPixmap.width();

            success = game->build(
                draggedType,
                co.gameSnapToGridX(co.screenToGameX(dropPos.x() - co.gameToScreenLength(effectiveWidth) / 2.0)),
                co.gameSnapToGridY(co.screenToGameY(dropPos.y() - co.gameToScreenLength(effectiveHeight) / 2.0)),
                orientation
                );

        } else {
            success = game->build(
                draggedType,
                co.gameSnapToGridX(co.screenToGameX(dropPos.x() - co.gameToScreenLength(draggedPixmap.width()) / 2.0)),
                co.gameSnapToGridY(co.screenToGameY(dropPos.y() - co.gameToScreenLength(draggedPixmap.height()) / 2.0))
                );
        }

        if (!success) {
            setmsg(game->getLastErreur());
        } else {
            isDragging = false;
            update();
        }

        return;
    }

    // --- Clic nulle part / annulation ---
    getInterfaceBuilding()->target = nullptr;
    orientation = UP;
}




void GameDisplay::keyPressEvent(QKeyEvent *event)
{
    // QPainter painter;



    switch (event->key()) {
    case Qt::Key_Q:
        co.modifyScrollX(-20);
        break;
    case Qt::Key_D:
        co.modifyScrollX(20);
        break;
    case Qt::Key_Z:
        co.modifyScrollY(-20);
        break;
    case Qt::Key_S:
        co.modifyScrollY(20);
        break;
    case Qt::Key_F10:
        game->addMatter(100000000);
    default:
        break;
    }

    interfaceBuilding* ib = getInterfaceBuilding();
    if (ib && ib->target)
    {
        Building* targetBuilding = dynamic_cast<Building*>(ib->target);
        if (!targetBuilding) return;

        switch (event->key())
        {
        case Qt::Key_1:
        case Qt::Key_Ampersand:
            game->addMatter(targetBuilding->getUserDestroyResources());
            resetInterfaceBuilding();
            break;
        case Qt::Key_2:
        case Qt::Key_Eacute:
            targetBuilding->repair();
            break;
        case Qt::Key_3:
        case Qt::Key_QuoteDbl:
            if(targetBuilding->isDisabled())
            {
                targetBuilding->setDisabledState(false);
            }
            else
            {
                targetBuilding->setDisabledState(true);
            }
            break;
        case Qt::Key_4 :
        case Qt::Key_Apostrophe:
            if (targetBuilding->getUpgradeCost() < game->getCurrentMatter())
            {
                targetBuilding->upgrade();
            }
            break;
        default:
            break;
        }
    }

    if (!isDragging and event->key() == Qt::Key_Escape) {
        game->invertepaused();
        int ret = QMessageBox::question(this, "Retour au menu", "Voulez-vous vraiment retourner au menu principal ?");
        if (ret == QMessageBox::Yes) {
            emit requestGoToHome();
        }
        else
        {
            game->invertepaused();
        }
    } else if (event->key() == Qt::Key_Space) {
        game->invertepaused();
    } else {
        QWidget::keyPressEvent(event);
    }


    if (event->key() == Qt::Key_Escape && isDragging) {
        isDragging = false;
        update();
    }

    if (event->key() == Qt::Key_R && isDragging && (
            draggedType == CANNON || draggedType == MINIGUN || draggedType == ROCKETLAUNCHER || draggedType == GIGALASER || draggedType==SPADEFLOOR || draggedType==SHOCKWAVEGRENADELAUNCHER || draggedType==FLAMETHROWER
            )) {
        orientation = static_cast<Orientation>((orientation + 1) % 4); // UP → RIGHT → DOWN → LEFT
        update();
        return;
    }

}

void GameDisplay::wheelEvent(QWheelEvent *event)
{
    double numDegrees = event->angleDelta().y() / 600.0;
    QPoint mousePos = mapFromGlobal(QCursor::pos());

    // Pour zoomer sur la souris, il faut ajuster l'offset pour que le point sous la souris reste fixe
    double beforeZoomX = co.screenToGameX(mousePos.x());
    double beforeZoomY = co.screenToGameY(mousePos.y());

    co.modifyZoom(numDegrees);

    double afterZoomX = co.screenToGameX(mousePos.x());
    double afterZoomY = co.screenToGameY(mousePos.y());

    // Correction: ajuster l'offset pour garder le point sous la souris fixe
    // La différence doit être appliquée en coordonnées monde, pas écran
    co.modifyScrollX(beforeZoomX - afterZoomX);
    co.modifyScrollY(beforeZoomY - afterZoomY);

    event->accept();
}

void GameDisplay::mouseMoveEvent(QMouseEvent *event)
{
    currentMousePos = event->pos();

    isHoveringIcon = false;
    for (const BuildingIcon &icon : buildingIcons)
    {
        if (icon.zone.contains(event->pos()))
        {
            hoveredBuildingType = icon.type;
            hoveredIconZone = icon.zone;
            isHoveringIcon = true;
            break;

        }
    }

    // Vérifier si la souris est au-dessus d'un des rectangles de l'interface de construction
    interfaceBuilding *aInterfaceBuilding = getInterfaceBuilding();
    if (aInterfaceBuilding && aInterfaceBuilding->target) {
        if (aInterfaceBuilding->getButtonDestroyRect().contains(event->pos())) {
            aInterfaceBuilding->setMousePointRect(0);
        }
        else if (aInterfaceBuilding->getButtonRepairRect().contains(event->pos())) {
            aInterfaceBuilding->setMousePointRect(1);
        }
        else if (aInterfaceBuilding->getButtonSwitchStatusRect().contains(event->pos())) {
            aInterfaceBuilding->setMousePointRect(2);
        }
        else if (aInterfaceBuilding->getButtonUpgradeRect().contains(event->pos())) {
            aInterfaceBuilding->setMousePointRect(3);
        }
        else {
            aInterfaceBuilding->setMousePointRect(-1);
        }
    }
}

void GameDisplay::drawBuildings(QPainter *painter)
{
    if (!game || !painter) {
        return;
    }

    std::vector<Obstacle*> *obstacles = game->getObstacles();
    for (Obstacle* obstacle : *obstacles)
    {
        if (!obstacle) continue; // Sécurité

        if (dynamic_cast<Building*>(obstacle)->isBroken()) continue;

        // Obtenir largeur/hauteur selon orientation
        // int width = obstacle->getWidth();
        // int height = obstacle->getHeight();

        Building *building_ptr = dynamic_cast<Building*>(obstacle);


        if (building_ptr && !building_ptr->isBroken())
        {
            if (building_ptr && !building_ptr->isBroken())
            {
                // qDebug() << "Type:" << building_ptr->getType();
                // qDebug() << "Path:" << building_ptr->getPath();
                // qDebug() << "Width:" << buildingInformation[building_ptr->getType()].width
                //          << "Height:" << buildingInformation[building_ptr->getType()].height;

                int scrX = co.gameToScreenX(obstacle->getX());
                int scrY = co.gameToScreenY(obstacle->getY());

                int scrW = co.gameToScreenLength(buildingInformation[building_ptr->getType()].width);
                int scrH = co.gameToScreenLength(buildingInformation[building_ptr->getType()].height);


                // --- DÉBUT DE LA LOGIQUE POUR LE DÉCALAGE VISUEL DU GIGALASER ---
                Weapon* weapon_ptr = dynamic_cast<Weapon*>(obstacle);
                if (weapon_ptr && building_ptr->getType() == GIGALASER)
                {
                    if (weapon_ptr->getOrientation() == LEFT || weapon_ptr->getOrientation() == RIGHT)
                    {
                        int oneGridUnitScreenLength = co.gameToScreenLength(10);
                        scrX += oneGridUnitScreenLength;
                        scrY -= oneGridUnitScreenLength;
                    }
                }
                // --- FIN DE LA LOGIQUE POUR LE DÉCALAGE VISUEL DU GIGALASER ---


                painter->save();
                QString path = building_ptr->getPath();
                QPixmap buildingImg = getCachedPixmap(path);
                if (buildingImg.isNull()) {
                    buildingImg = getCachedPixmap(":/images/batiments/TextureBug.png");
                }
                else {
                    qreal centerX = scrX + scrW / 2.0;
                    qreal centerY = scrY + scrH / 2.0;
                    Weapon* weapon_ptr = dynamic_cast<Weapon*>(obstacle);

                    // Appliquer rotation si c'est une arme
                    if (weapon_ptr) {
                        painter->translate(centerX, centerY);
                        switch (weapon_ptr->getOrientation()) {
                        case UP:    painter->rotate(0);   break;
                        case RIGHT: painter->rotate(90);  break;
                        case DOWN:  painter->rotate(180); break;
                        case LEFT:  painter->rotate(270); break;
                        default:    break;
                        }
                        painter->translate(-centerX, -centerY);
                    }
                }

                // Redimensionner pixmap exactement à la taille scrW x scrH sans garder le ratio (pour correspondre à la hitbox)
                QPixmap scaled = buildingImg.scaled(scrW, scrH, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);

                // Dessiner la hitbox semi-transparente à la même place que l'image
                painter->setBrush(QColor(0, 0, 0, 128));
                painter->setPen(Qt::NoPen);
                painter->drawRect(scrX, scrY, scrW, scrH);

                // Dessiner l'image
                painter->drawPixmap(scrX, scrY, scaled);
                painter->restore();

                // Si le bâtiment est désactivé, afficher un "!" centré dessus
                if (building_ptr->isDisabled()) {
                    painter->setPen(Qt::white);
                    painter->setFont(QFont("Arial", 24, QFont::Bold));
                    QRectF textRect(scrX, scrY, scrW, scrH);
                    painter->drawText(textRect, Qt::AlignCenter, "!");
                }
            }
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
        if (!projectile->hasTouched() ) {
            //qDebug() << "drawProjectiles - Dessin du projectile à x:" << projectile->getX() << "y:" << projectile->getY();

            // Ici, vous pouvez ajouter des dynamic_cast pour différents types de projectiles
            // Par exemple, si vous aviez une classe "Laser" ou "Missile"
            Bullet* bullet_ptr = dynamic_cast<Bullet*>(projectile);
            Missile* missile_ptr = dynamic_cast<Missile*>(projectile);

            if (bullet_ptr) {
                // C'est une balle, dessinons-la en vert
                painter->setPen(Qt::darkGreen);
                painter->setBrush(Qt::green);
            }
            else if (missile_ptr)
            {
                painter->setPen(Qt::darkRed);
                painter->setBrush(Qt::red);
            }
            else {
                // Type de projectile par défaut
                painter->setPen(Qt::darkMagenta);
                painter->setBrush(Qt::magenta);
            }

            QRect rect(co.gameToScreenX(projectile->getX()), co.gameToScreenY(projectile->getY()),
                       co.gameToScreenLength(projectile->getWidth()), co.gameToScreenLength(projectile->getHeight()));
            painter->drawRect(rect);
        }
    }

    std::vector<Explosion*> &explosions = game->getExplosions();  // référence au vrai tableau

    for (int i = static_cast<int>(explosions.size()) - 1; i >= 0; --i)
    {
        Explosion* e = explosions[i];
        if (!e) continue;

        double screenX = co.gameToScreenX(e->impactCenterX);
        double screenY = co.gameToScreenY(e->impactCenterY);
        double screenRadius = co.gameToScreenLength(e->radius);

        QRectF circleRect(
            screenX - screenRadius,
            screenY - screenRadius,
            screenRadius * 2,
            screenRadius * 2 );
        painter->setBrush(e->color);
        painter->setPen(Qt::NoPen);
        painter->drawEllipse(circleRect);


        e->duration -= 0.05;
        if (e->duration <= 0.0)
        {
            delete e;
            explosions.erase(explosions.begin() + i);
        }
    }
    std::vector<Zap*>& zaps = game->getZaps();

    for (int i = static_cast<int>(zaps.size()) - 1; i >= 0; --i)
    {
        Zap* zap = zaps[i];
        if (!zap) continue;

        double screenStartX = co.gameToScreenX(zap->startX);
        double screenStartY = co.gameToScreenY(zap->startY);
        double screenEndX = co.gameToScreenX(zap->endX);
        double screenEndY = co.gameToScreenY(zap->endY);


        QPen pen(QColor(0,0,200,50));
        pen.setWidth(6);
        painter->setPen(pen);

        double dx = screenEndX - screenStartX;
        double dy = screenEndY - screenStartY;
        double length = std::sqrt(dx * dx + dy * dy);

        if (length < 1.0)
        {
            zap->duration = 0;
            continue;
        }

        double unitDx = dx / length;
        double unitDy = dy / length;

        double perpDx = -unitDy;
        double perpDy = unitDx;

        QVector<QPointF> points;
        points.append(QPointF(screenStartX, screenStartY));

        int numSegments = 3;
        for (int j = 1; j <= numSegments; ++j) {
            double ratio = static_cast<double>(j) / (numSegments + 1);
            double currentX = screenStartX + dx * ratio;
            double currentY = screenStartY + dy * ratio;

            double offsetAmount = 10.0 * (zap->duration / 0.1);
            if (i % 2 == 1)
            {
                currentX += perpDx * offsetAmount;
                currentY += perpDy * offsetAmount;
            } else {
                currentX -= perpDx * offsetAmount;
                currentY -= perpDy * offsetAmount;
            }
            points.append(QPointF(currentX, currentY));
        }

        points.append(QPointF(screenEndX, screenEndY));

        // Dessiner la polyligne
        painter->drawPolyline(points);
        painter->restore();

        double dtDisplay = 0.02;
        zap->duration -= dtDisplay;

        if (zap->duration <= 0.0) {
            delete zap;
            zaps.erase(zaps.begin() + i);
        }
    }

    std::vector<Fire*>& fires = game->getFires();

    for (int i = static_cast<int>(fires.size()) - 1; i >= 0; --i)
    {
        Fire* f = fires[i];
        if (!f) continue;
        QPointF start(co.gameToScreenX(f->startX), co.gameToScreenY(f->startY));
        QPointF end(co.gameToScreenX(f->endX), co.gameToScreenY(f->endY));
        double screenRadius = co.gameToScreenLength(f->radius);
        QPainterPath path;
        path.moveTo(start);
        path.arcTo(end.x() - screenRadius, end.y() - screenRadius,
                   screenRadius * 2, screenRadius * 2,
                   QLineF(end, start).angle(), 30);
        path.closeSubpath();
        painter->save();
        painter->setBrush(QColor(252, 124, 10, 100));
        painter->setPen(Qt::NoPen);
        painter->drawPath(path);
        painter->restore();
        f->duration -= 0.05;
        if (f->duration <= 0.0) {
            delete f;
            fires.erase(fires.begin() + i);
        }
    }

    std::vector<Laser*>& lasers = game->getLasers();

    for (int i = static_cast<int>(lasers.size()) - 1; i >= 0; --i)
    {
        Laser* l = lasers[i];
        if (!l) continue;
        double screenX = co.gameToScreenX(l->rect.x());
        double screenY = co.gameToScreenY(l->rect.y());
        double screenWidth = co.gameToScreenLength(l->rect.width());
        double screenHeight = co.gameToScreenLength(l->rect.height());

        QRectF screenRect(screenX, screenY, screenWidth, screenHeight);

        painter->save();

        painter->setBrush(QColor(0, 255, 0, 100));
        painter->setPen(QColor(0, 255, 0, 100));

        painter->drawRect(screenRect);

        painter->restore();

        l->duration -= 0.05;

        if (l->duration <= 0.0) {
            delete l;
            lasers.erase(lasers.begin() + i);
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
    QString path;
    for (Enemy* enemy: *enemies)
    {
        if (!enemy->isDead())
        {
            if(!enemy->isAttacking())
            {
                QString path = enemy->getPath();
                QPixmap enemyImg = getCachedPixmap(path);
                if (enemyImg.isNull()) {
                    enemyImg = getCachedPixmap(":/images/batiments/texturebug.png");
                }
                // qDebug()<<"path"<<path;


                QPixmap scaled = enemyImg.scaled(co.gameToScreenLength(enemy->getWidth()), co.gameToScreenLength(enemy->getHeight()), Qt::KeepAspectRatio, Qt::SmoothTransformation);
                painter->drawPixmap(co.gameToScreenX(enemy->getX()), co.gameToScreenY(enemy->getY()), scaled);
            }
            else if(enemy->getTargetBuilding() != nullptr)
            {
                // animation enemy qui tape
                painter->setBrush(QColor(255, 0, 0, 127));
                painter->drawRect(co.gameToScreenX(enemy->getTargetBuilding()->getX()), co.gameToScreenY(enemy->getTargetBuilding()->getY()),
                                  co.gameToScreenLength(enemy->getTargetBuilding()->getWidth()), co.gameToScreenLength(enemy->getTargetBuilding()->getHeight()));

            }

            double enemyCenterX = co.gameToScreenX(enemy->getX() + enemy->getWidth() / 2.0);
            double enemyCenterY = co.gameToScreenY(enemy->getY() + enemy->getHeight() / 2.0);


            // DEBUIT CERCLE DE SOIN
            General* general = dynamic_cast<General*>(enemy);
            if (general)
            {
                painter->setPen(QPen(QColor(0, 255, 0, 25)));
                painter->setBrush(QColor(0, 255, 0, 40));
                double centerX = co.gameToScreenX(enemy->getX() + enemy->getWidth() / 2.0);
                double centerY = co.gameToScreenY(enemy->getY() + enemy->getHeight() / 2.0);
                double radius = co.gameToScreenLength(general->getHealRange());
                painter->drawEllipse(QPointF(centerX, centerY), radius, radius);
            }

            // Fin du cercle de soin


            // Calcul de la distance avec la souris
            double dx = currentMousePos.x() - enemyCenterX;
            double dy = currentMousePos.y() - enemyCenterY;
            double distance = std::sqrt(dx * dx + dy * dy);

            if (distance < 50.0)
            {
                double ratio = enemy->getPercentHp();
                if (ratio <= 0) return;
                int enemyX = co.gameToScreenX(enemy->getX());
                int enemyY = co.gameToScreenY(enemy->getY());
                int enemyW = co.gameToScreenLength(enemy->getWidth());

                if (std::isnan(ratio) || std::isinf(ratio) || ratio < 0.0)
                    ratio = 0.0;
                else if (ratio > 1.0)
                    ratio = 1.0;

                const int barWidth = 50;
                const int barHeight = 3;
                int barX = enemyX + (enemyW - barWidth) / 2 ;
                int barY = enemyY - 3;

                int greenWidth = static_cast<int>(ratio * barWidth);
                int redWidth = barWidth - greenWidth ;

                // Barre verte (vie restante)

                painter->setPen(Qt::NoPen);
                painter->setBrush(Qt::green);
                painter->drawRect(barX, barY, greenWidth, barHeight);


                // Barre rouge (vie perdue)

                painter->setPen(Qt::NoPen);
                painter->setBrush(Qt::red);
                painter->drawRect(barX + greenWidth, barY, redWidth, barHeight);

            }
        }
    }
}

interfaceBuilding* GameDisplay::getInterfaceBuilding() {
    return theInterfaceBuilding;
}

void GameDisplay::resetInterfaceBuilding() {
    theInterfaceBuilding->target = nullptr;
}

// void GameDisplay::drawInformationsBuilding(QPainter *painter, BuildingType type, const QRect& iconZone)
// {
//     QString name;
//     double damage;
//     double attackDelay;
//     int attackCost;
//     int energyConsumption;
//     int productionCost;

//     switch (type)
//     {
//     case CANNON:
//         name = "Cannon";
//         damage = buildingInformation[type].atk_dmg;
//         attackDelay = buildingInformation[type].atk_delay;
//         attackCost = buildingInformation[type].atk_cost;
//         energyConsumption = buildingInformation[type].energy_consumption;
//         productionCost = buildingInformation[type].building_cost;
//         break;
//     case MINIGUN:
//         name = "Minigun";
//         damage = buildingInformation[type].atk_dmg;
//         attackDelay = buildingInformation[type].atk_delay;
//         attackCost = buildingInformation[type].atk_cost;
//         energyConsumption = buildingInformation[type].energy_consumption;
//         productionCost = buildingInformation[type].building_cost;
//         break;
//     case ROCKETLAUNCHER:
//         name = "Rocket Launcher";
//         damage = buildingInformation[type].atk_dmg;
//         attackDelay = buildingInformation[type].atk_delay;
//         attackCost = buildingInformation[type].atk_cost;
//         energyConsumption = buildingInformation[type].energy_consumption;
//         productionCost = buildingInformation[type].building_cost;
//         break;
//     case SOLAR:
//         name = "Solar Panel";
//         damage = buildingInformation[type].atk_dmg;
//         attackDelay = buildingInformation[type].atk_delay;
//         attackCost = buildingInformation[type].atk_cost;
//         energyConsumption = buildingInformation[type].energy_consumption;
//         productionCost = buildingInformation[type].building_cost;
//         break;
//     case EXTRACTOR:
//         name = "Extractor";
//         damage = buildingInformation[type].atk_dmg;
//         attackDelay = buildingInformation[type].atk_delay;
//         attackCost = buildingInformation[type].atk_cost;
//         energyConsumption = buildingInformation[type].energy_consumption;
//         productionCost = buildingInformation[type].building_cost;
//         break;
//     case WALL:
//         damage = buildingInformation[type].atk_dmg;
//         attackDelay = buildingInformation[type].atk_delay;
//         attackCost = buildingInformation[type].atk_cost;
//         energyConsumption = buildingInformation[type].energy_consumption;
//         productionCost = buildingInformation[type].building_cost;
//         break;
//     case SPADEFLOOR:
//         damage = buildingInformation[type].atk_dmg;
//         attackDelay = buildingInformation[type].atk_delay;
//         attackCost = buildingInformation[type].atk_cost;
//         energyConsumption = buildingInformation[type].energy_consumption;
//         productionCost = buildingInformation[type].building_cost;
//         break;
//     case SHOCKWAVEGRENADELAUNCHER:
//         name = "Shockwave grenade launcher";
//         damage = buildingInformation[type].atk_dmg;
//         attackDelay = buildingInformation[type].atk_delay;
//         attackCost = buildingInformation[type].atk_cost;
//         energyConsumption = buildingInformation[type].energy_consumption;
//         productionCost = buildingInformation[type].building_cost;
//         break;
//     case GIGALASER:
//         name = "GigaLaser";
//         damage = buildingInformation[type].atk_dmg;
//         attackDelay = buildingInformation[type].atk_delay;
//         attackCost = buildingInformation[type].atk_cost;
//         energyConsumption = buildingInformation[type].energy_consumption;
//         productionCost = buildingInformation[type].building_cost;
//         break;
//     case FLAMETHROWER:
//         name = "Lance-Flamme";
//         damage = buildingInformation[type].atk_dmg;
//         attackDelay = buildingInformation[type].atk_delay;
//         attackCost = buildingInformation[type].atk_cost;
//         energyConsumption = buildingInformation[type].energy_consumption;
//         productionCost = buildingInformation[type].building_cost;
//         break;
//     case TESLA:
//         name = "Tesla";
//         damage = buildingInformation[type].atk_dmg;
//         attackDelay = buildingInformation[type].atk_delay;
//         attackCost = buildingInformation[type].atk_cost;
//         energyConsumption = buildingInformation[type].energy_consumption;
//         productionCost = buildingInformation[type].building_cost;
//         break;
//     default:
//         name = "Unknown Type";
//         damage = 0;
//         attackDelay = 0;
//         attackCost = 0;
//         energyConsumption = 0;
//         productionCost = 0;
//         break;
//     }

//     // Augmenter la hauteur pour supporter 2 lignes de texte
//     int infoRectWidth = 200;
//     int infoRectHeight = 165;
//     int infoRectX = iconZone.x() + (iconZone.width() - infoRectWidth) / 2;
//     int infoRectY = iconZone.y() - infoRectHeight - 20;

//     QRect infoRect(infoRectX, infoRectY, infoRectWidth, infoRectHeight);
//     painter->setBrush(QColor(90, 90, 90, 90));
//     painter->setPen(Qt::NoPen);
//     painter->drawRect(infoRect);
//     // Triangle en dessous du rectangle
//     QPoint triangleTop(infoRect.center().x(), infoRect.bottom() + 10); // la pointe
//     QPoint triangleLeft(infoRect.center().x() - 10, infoRect.bottom());
//     QPoint triangleRight(infoRect.center().x() + 10, infoRect.bottom());
//     QPolygon triangle;
//     triangle << triangleTop << triangleRight << triangleLeft;

//     painter->drawPolygon(triangle);
//     painter->setPen(Qt::white);
//     painter->setFont(QFont("Arial", 11, QFont::Bold));

//     // Permet le retour à la ligne
//     QRect nameRect(infoRect.x() + 10, infoRect.y() + 15, infoRect.width() - 20, 45);
//     painter->drawText(nameRect, Qt::AlignLeft | Qt::TextWordWrap, name);

//     painter->setFont(QFont("Arial", 10));

//     // Décalage de toutes les lignes suivantes
//     painter->drawText(QRect(infoRect.x() + 10, infoRect.y() + 70, infoRect.width(), 15), Qt::AlignLeft, QString("Damage: %1").arg(damage));
//     painter->drawText(QRect(infoRect.x() + 10, infoRect.y() + 85, infoRect.width(), 15), Qt::AlignLeft, QString("Attack Delay: %1").arg(attackDelay));
//     painter->drawText(QRect(infoRect.x() + 10, infoRect.y() + 100, infoRect.width(), 15), Qt::AlignLeft, QString("Attack Cost: %1").arg(attackCost));
//     painter->drawText(QRect(infoRect.x() + 10, infoRect.y() + 115, infoRect.width(), 15), Qt::AlignLeft, QString("Energy: %1").arg(-energyConsumption));
//     painter->drawText(QRect(infoRect.x() + 10, infoRect.y() + 130, infoRect.width(), 15), Qt::AlignLeft, QString("Building Cost: %1").arg(productionCost));
// }

void GameDisplay::drawInformationsBuilding(QPainter *painter, BuildingType type, const QRect& iconZone)
{
    static const std::map<BuildingType, QString> buildingNames = {
        {CANNON, "Cannon"},
        {MINIGUN, "Minigun"},
        {ROCKETLAUNCHER, "Rocket Launcher"},
        {SOLAR, "Solar Panel"},
        {EXTRACTOR, "Extractor"},
        {WALL, "Wall"},
        {SPADEFLOOR, "Spade Floor"},
        {SHOCKWAVEGRENADELAUNCHER, "Shockwave Grenade Launcher"},
        {GIGALASER, "GigaLaser"},
        {FLAMETHROWER, "Flamethrower"},
        {TESLA, "Tesla"}
    };

    QString name = "Unknown Type";
    auto it = buildingNames.find(type);
    if (it != buildingNames.end()) {
        name = it->second;
    }

    auto& info = buildingInformation[type];
    double damage = info.atk_dmg;
    double attackDelay = info.atk_delay;
    int attackCost = info.atk_cost;
    int energyConsumption = info.energy_consumption;
    int productionCost = info.building_cost;

    // Position et taille
    int width = 220;
    int height = 180;
    int x = iconZone.x() + (iconZone.width() - width) / 2;
    int y = iconZone.y() - height - 25;

    QRect infoRect(x, y, width, height);

    // Ombre portée douce
    painter->setRenderHint(QPainter::Antialiasing, true);
    QColor shadowColor(0, 0, 0, 80);
    for (int i = 5; i >= 1; --i) {
        painter->setBrush(shadowColor);
        painter->setPen(Qt::NoPen);
        painter->drawRoundedRect(infoRect.adjusted(i, i, i, i), 10, 10);
        shadowColor.setAlpha(shadowColor.alpha() - 15);
    }
    int transparency = 150;
    // Fond semi-transparent avec coins arrondis
    painter->setBrush(QColor(40, 40, 40, transparency));
    painter->setPen(Qt::NoPen);
    painter->drawRoundedRect(infoRect, 10, 10);

    // Triangle sous la boite
    QPoint triangleTop(infoRect.center().x(), infoRect.bottom() + 12);
    QPoint triangleLeft(infoRect.center().x() - 12, infoRect.bottom());
    QPoint triangleRight(infoRect.center().x() + 12, infoRect.bottom());
    QPolygon triangle;
    triangle << triangleTop << triangleRight << triangleLeft;
    painter->setBrush(QColor(40, 40, 40, transparency));
    painter->drawPolygon(triangle);

    // Texte du nom avec effet de contour léger
    painter->setFont(QFont("Segoe UI", 14, QFont::Bold));
    painter->setPen(QPen(Qt::black, 3));
    painter->drawText(infoRect.adjusted(15, 20, -15, 0), Qt::AlignTop | Qt::AlignLeft, name);
    painter->setPen(Qt::white);
    painter->drawText(infoRect.adjusted(15, 20, -15, 0), Qt::AlignTop | Qt::AlignLeft, name);

    // Police pour les infos
    painter->setFont(QFont("Segoe UI", 11));
    painter->setPen(QColor(200, 200, 200));

    // Positions décalées
    int lineHeight = 20;
    int baseY = y + 60;


    painter->drawText(x + 20, baseY + lineHeight * 0, " Damage: " + QString::number(damage, 'f', 1));
    painter->drawText(x + 20, baseY + lineHeight * 1, " Attack Delay: " + QString::number(attackDelay, 'f', 2) + "s");
    painter->drawText(x + 20, baseY + lineHeight * 2, " Attack Cost: " + QString::number(attackCost));
    painter->drawText(x + 20, baseY + lineHeight * 3, " Energy: " + QString::number(-energyConsumption));
    painter->drawText(x + 20, baseY + lineHeight * 4, " Build Cost: " + QString::number(productionCost));
}


QPixmap GameDisplay::getCachedPixmap(QString path) {
    if (!imageCache.contains(path)) {
        imageCache[path] = QPixmap(path);
    }
    return imageCache[path];
}
