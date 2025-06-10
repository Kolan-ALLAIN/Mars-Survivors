#include <QEvent>
#include "gamedisplay.h"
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
    game->spawnEnemies(SOLDIER, 3);

    // Build the buildings (type, x, y, width, height)
    game->build(SOLAR, 200, 200);
    game->build(EXTRACTOR, 200, 300);
    game->build(ROCKET, 400, 400);
    //game->build(CANNON, 50, 50);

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
    drawInterfaceBuilding(&painter);
    drawInterface(&painter);

    // Image qui suit la souris pendant le drag
    if (isDragging && !draggedPixmap.isNull()) {
        QPoint mousePos = mapFromGlobal(QCursor::pos());
        QPoint center = mousePos;
        QPoint drawPos = mousePos - QPoint(draggedPixmap.width() / 2, draggedPixmap.height() / 2);

        painter.save();
        painter.translate(center);
        painter.rotate(orientation * 90);
        painter.translate(-center);
        painter.drawPixmap(drawPos, draggedPixmap);
        painter.restore();

        // Optionnel : effet de surbrillance
        painter.setBrush(QColor(0, 0, 0, 128));
        painter.drawRect(drawPos.x(), drawPos.y(), draggedPixmap.width(), draggedPixmap.height());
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
    ui->label_score->setText("score : "+QString::number(game->getGameScore()));
}

void GameDisplay::initializeBuildingIcons()
{
    if (!buildingIcons.isEmpty()) return;

    QStringList imagePaths = {
        ":/images/batiments/canon.png",
        ":/images/batiments/panneau_solaire.png",
        ":/images/batiments/extracteur.png",
        ":/images/batiments/wall.png",
        ":/images/batiments/minigun.png",
        ":/images/batiments/GigaLaser.png",
    };

    std::vector<BuildingType> types = {CANNON, SOLAR, EXTRACTOR,WALL,MINIGUN,GIGALASER};

    for (int i = 0; i < imagePaths.size(); i++) {
        QPixmap img(imagePaths[i]);
        if (img.isNull()) {
            qDebug() << "Erreur chargement image :" << imagePaths[i];
        }
        buildingIcons.append({QRect(), img, types[i]});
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

void GameDisplay::drawInterfaceBuilding(QPainter *painter)
{
    interfaceBuilding * aInterfaceBuilding = getInterfaceBuilding();
    if (aInterfaceBuilding == nullptr)
    {
        return;
    }
    Obstacle* target =aInterfaceBuilding->target;
    if (!target)
        return;
    int targetX = target->getX();
    int targetY = target->getY();
    int targetW = target->getWidth();
    int targetH = target->getHeight();

    // Dessiner le cercle de portée d'attaque
    Weapon* WeaponTarget = dynamic_cast<Weapon*>(target);
    if (WeaponTarget)
    {
        Orientation WeaponOrientation = WeaponTarget->getOrientation();
        int atkRange = WeaponTarget->getAtkRange();
        // Centre du bâtiment
        QPointF center(targetX + targetW / 2.0, targetY + targetH / 2.0);
        // Zone du cercle complet
        QRectF arcRect(center.x() - atkRange, center.y() - atkRange,
                       atkRange * 2, atkRange * 2);
        // Définition de l'angle de départ
        int startAngle = 0;
        GigaLaser* gigalaser = dynamic_cast<GigaLaser*>(target);

        if (gigalaser)
        {
            int addx = 0, addy = 0;
            switch (WeaponOrientation)
            {
            case UP:
                addx = 60;
                addy = -120;
                break;
            case RIGHT:
                addx = 200;
                addy = 60;
                break;
            case DOWN:
                addx = 60;
                addy = 200;
                break;
            case LEFT:
                addx = -120;
                addy = 60;
                break;
            default:
                addx = -60;
                addy = -120;
                break;
            }

            painter->setBrush(QColor(0, 0, 255, 35)); // bleu transparent
            painter->setPen(QPen(QColor(0, 0, 255, 35), 2)); // bordure bleue
            painter->drawRect(WeaponTarget->getX(),WeaponTarget->getY(),addx,addy);
        }



        else {

            switch (WeaponOrientation)
            {
            case UP:
                startAngle = 45 * 16; // en seizièmes de degrés
                break;
            case RIGHT:
                startAngle = -45 * 16;
                break;
            case DOWN:
                startAngle = 225 * 16;
                break;
            case LEFT:
                startAngle = 135 * 16;
                break;
            default:
                break;
            }
            // Angle à couvrir (90°)
            int spanAngle = 90 * 16;
            painter->save();
            painter->setBrush(QColor(0, 0, 255, 35)); // bleu transparent
            painter->setPen(QPen(QColor(0, 0, 255, 35), 2)); // bordure bleue
            painter->drawPie(arcRect, startAngle, spanAngle);
            painter->restore();

        }
    }

    const int interfaceWidth = 150;
    const int interfaceHeight = 100;
    int interfaceX = targetX + (targetW - interfaceWidth) / 2;
    int interfaceY = targetY + targetH + 10;

    // Empêche l'interface de sortir de l'écran à gauche
    if (interfaceX < 0)
        interfaceX = 0;

    // Empêche de dépasser à droite
    if (interfaceX + interfaceWidth > width())
        interfaceX = width() - interfaceWidth;
    if (WeaponTarget)
    {
        Orientation WeaponOrientation = WeaponTarget->getOrientation();
        // Empêche de dépasser en bas de l'écran
        if (interfaceY + interfaceHeight > height() or WeaponOrientation==DOWN )
            interfaceY = targetY - interfaceHeight - 10;
    }
    else
    {
        if (interfaceY + interfaceHeight > height())
            interfaceY = targetY - interfaceHeight - 10;
    }

    if (interfaceY < 0)
        interfaceY = 0;

    int buildingCenterX = targetX + targetW / 2;

    // Contraint la flèche à rester dans le rectangle de l’interface
    int arrowCenterX = std::clamp(buildingCenterX, interfaceX + 10, interfaceX + interfaceWidth - 10);

    // Si interface est affichée au-dessus du bâtiment
    bool isAbove = (interfaceY + interfaceHeight <= targetY);

    // Coordonnées du triangle
    QPointF arrowTop, arrowLeft, arrowRight;

    if (isAbove) {
        // Flèche vers le bas (triangle inversé)
        arrowTop = QPointF(arrowCenterX, interfaceY + interfaceHeight + 10);
        arrowLeft = QPointF(arrowCenterX - 10, interfaceY + interfaceHeight);
        arrowRight = QPointF(arrowCenterX + 10, interfaceY + interfaceHeight);
    } else {
        // Flèche vers le haut (classique)
        arrowTop = QPointF(arrowCenterX, interfaceY - 10);
        arrowLeft = QPointF(arrowCenterX - 10, interfaceY);
        arrowRight = QPointF(arrowCenterX + 10, interfaceY);
    }

    QPolygonF arrow;
    arrow << arrowTop << arrowLeft << arrowRight;

    painter->save();
    painter->setBrush(QColor(90, 90, 90, 90)); // même couleur que le fond du rectangle
    painter->setPen(Qt::NoPen);
    painter->drawPolygon(arrow);
    painter->restore();

    painter->save();
    painter->setBrush(QColor(90, 90, 90, 90)); // Gris transparent
    painter->setPen(Qt::NoPen);
    painter->drawRect(interfaceX, interfaceY, interfaceWidth, interfaceHeight);
    painter->restore();


    const int textY = interfaceY + 10;
    const int barY = interfaceY + 40;
    const int barX = interfaceX + 25;
    const int barWidth = 100;
    const int barHeight = 10;

    Building* buildingTarget = dynamic_cast<Building*>(target);
    if (buildingTarget)
    {
        if (buildingTarget)
        {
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
            default:                                                                break;
            }

            painter->save();
            painter->setPen(Qt::white);
            painter->setFont(QFont("Arial", 10, QFont::Bold));
            painter->drawText(QRect(interfaceX, textY, interfaceWidth, 15), Qt::AlignCenter, name);

            switch (aInterfaceBuilding->getMousePointRect()) {
            case 0:
                painter->drawText(QRect(interfaceX, textY + 15, interfaceWidth, 15), Qt::AlignCenter,
                                  aInterfaceBuilding->getText(0).arg(buildingLevel));
                painter->restore();
                break;
            case 1:
                painter->drawText(QRect(interfaceX, textY + 15, interfaceWidth, 15), Qt::AlignCenter,
                                  aInterfaceBuilding->getText(1).arg(buildingTarget->getRepairCost()));
                painter->restore();
                break;
            case 2:
                painter->drawText(QRect(interfaceX, textY + 15, interfaceWidth, 15), Qt::AlignCenter,
                                  aInterfaceBuilding->getText(2).arg(-buildingTarget->getEnergyConsumption()));
                painter->restore();
                break;
            case 3:
                painter->drawText(QRect(interfaceX, textY + 15, interfaceWidth, 15), Qt::AlignCenter,
                                  aInterfaceBuilding->getText(3).arg(buildingTarget->getUpgradeCost()));
                painter->restore();
                break;
            default:
                painter->drawText(QRect(interfaceX, textY + 15, interfaceWidth, 15), Qt::AlignCenter,
                                  QString("Level : %1").arg(buildingLevel));
                painter->restore();
                break;
            }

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
        }
    }

    const int buttonSize = 25;
    const int buttonSpacing = 5;
    const int switchW = 51;
    const int switchH = 22;
    const int totalButtonsWidth = 3 * buttonSize + 2 * buttonSpacing + switchW;
    const int buttonsY = barY + barHeight + 10;
    const int buttonsX = interfaceX + (interfaceWidth - totalButtonsWidth) / 2;

    painter->save();
    QString imagePaths[4];
    imagePaths[0] = ":/images/Delete.png";
    imagePaths[1] = ":/images/Repair.png";
    imagePaths[2] = (buildingTarget && buildingTarget->isDisabled()) ? ":/images/On.png" : ":/images/Off.png";
    imagePaths[3] = ":/images/Upgrade.png";

    for (int i = 0; i < 4; ++i)
    {
        int bx;
        QRect buttonRect;

        if (i == 2)
        {
            // switchStatus est un bouton rectangle
            bx = buttonsX + i * (buttonSize + buttonSpacing);
            buttonRect = QRect(bx, buttonsY, switchW, switchH);
        } else
        {
            bx = buttonsX + (i > 2 ? (i - 1) * (buttonSize + buttonSpacing) + switchW + buttonSpacing : i * (buttonSize + buttonSpacing));
            buttonRect = QRect(bx, buttonsY, buttonSize, buttonSize);
        }
        switch (i)
        {
        case 0: aInterfaceBuilding->setButtonDestroyRect(buttonRect); break;
        case 1: aInterfaceBuilding->setButtonRepairRect(buttonRect); break;
        case 2: aInterfaceBuilding->setButtonSwitchStatusRect(buttonRect); break;
        case 3: aInterfaceBuilding->setButtonUpgradeRect(buttonRect); break;
        }
        QPixmap icon(imagePaths[i]);
        if (!icon.isNull())
        {
            QPixmap scaled = icon.scaled(buttonRect.size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
            QPoint center = buttonRect.center() - QPoint(scaled.width()/2, scaled.height()/2);
            painter->drawPixmap(center, scaled);
        }
        else
        {
            painter->setBrush(Qt::red);
            painter->drawRect(buttonRect);
        }

        painter->restore();
    }
    painter->restore();
}



// void GameDisplay::mousePressEvent(QMouseEvent *event)
// {
//     std::vector<Obstacle*> *obstacles = game->getObstacles();
//     interfaceBuilding * aInterfaceBuilding = getInterfaceBuilding();

//     std::vector<Enemy*>* enemies = game->getEnemies();

//     if (aInterfaceBuilding->getButtonDestroyRect().contains(event->pos()))
//     {
//         Building* TagetBuilding = dynamic_cast<Building*>(aInterfaceBuilding->target);
//         if (TagetBuilding && TagetBuilding->isBroken()==false)
//         {
//             game->addMatter(TagetBuilding->getUserDestroyResources());
//             resetInterfaceBuilding();
//         }
//         return;
//     }
//     if (aInterfaceBuilding->getButtonRepairRect().contains(event->pos()))
//     {
//         Building* TagetBuilding = dynamic_cast<Building*>(aInterfaceBuilding->target);
//         if (TagetBuilding && TagetBuilding->isBroken()==false)
//         {
//             TagetBuilding->repair();
//         }
//         return;
//     }
//     if (aInterfaceBuilding->getButtonSwitchStatusRect().contains(event->pos()))
//     {
//         Building* TagetBuilding = dynamic_cast<Building*>(aInterfaceBuilding->target);
//         if (TagetBuilding && TagetBuilding->isBroken()==false)
//         {
//             if(TagetBuilding->isDisabled())
//             {
//                 TagetBuilding->setDisabledState(false);
//             }
//             else
//             {
//                 TagetBuilding->setDisabledState(true);
//             }
//         }
//         return;
//     }
//     if (aInterfaceBuilding->getButtonUpgradeRect().contains(event->pos()))
//     {
//         Building* TagetBuilding = dynamic_cast<Building*>(aInterfaceBuilding->target);
//         if (TagetBuilding && TagetBuilding->isBroken()==false)
//         {
//             if (TagetBuilding->getUpgradeCost() < game->getCurrentMatter())
//             {
//                 TagetBuilding->upgrade();
//             }

//         }
//         return;
//     }

//     for (Obstacle* obstacle : *obstacles)
//     {
//         Building* building = dynamic_cast<Building*>(obstacle);
//         if (!building || building->isBroken())
//             continue;

//         QRect buildingRect(obstacle->getX(), obstacle->getY(), obstacle->getWidth(), obstacle->getHeight());

//         if (buildingRect.contains(event->pos()))
//         {
//             if(getInterfaceBuilding()->target==obstacle)
//             {
//                 getInterfaceBuilding()->target=nullptr;
//             }
//             else
//             {
//                 getInterfaceBuilding()->target=obstacle;
//             }


//             return;
//         }
//     }

//     // Si on clique sur une icône de bâtiment
//     for (const BuildingIcon &icon : buildingIcons) {
//         if (icon.zone.contains(event->pos())) {
//             isDragging = true;
//             draggedPixmap = icon.image;

//             int scaleX = 40;
//             int scaleY = 40;

//             draggedType=icon.type;

//             draggedType = icon.type;
//             draggedPixmap = icon.image.scaled(scaleX, scaleY, Qt::KeepAspectRatio, Qt::SmoothTransformation);

//             currentMousePos = event->pos();
//             update();
//             getInterfaceBuilding()->target=nullptr;
//             return;
//         }
//     }

//     // Sinon, si on a un bâtiment en main, on essaie de le poser
//     if (isDragging) {
//         QPoint dropPos = event->pos();
//         bool success = false;

//         //choisir l'orientation
//         if(draggedType == CANNON or draggedType==MINIGUN or draggedType==GIGALASER)
//         {
//             success = game->build(draggedType, dropPos.x() - 20, dropPos.y() - 20, orientation);
//         }
//         else
//         {
//             success = game->build(draggedType, dropPos.x() - 20, dropPos.y() - 20);
//         }

//         if (!success) {
//             qDebug() << "Impossible de placer le bâtiment à la position ("
//                      << dropPos.x() << ", " << dropPos.y() << ")";
//         } else {
//             isDragging = false; // On a placé le bâtiment
//             update();
//         }
//     }
//     // si on click n
//     getInterfaceBuilding()->target=nullptr;

//     //reset de l'orientation
//     orientation = UP;
// }

void GameDisplay::mousePressEvent(QMouseEvent *event)
{
    std::vector<Obstacle*> *obstacles = game->getObstacles();
    interfaceBuilding * aInterfaceBuilding = getInterfaceBuilding();

    std::vector<Enemy*>* enemies = game->getEnemies();

    if (aInterfaceBuilding->getButtonDestroyRect().contains(event->pos()))
    {
        Building* TagetBuilding = dynamic_cast<Building*>(aInterfaceBuilding->target);
        if (TagetBuilding && TagetBuilding->isBroken()==false)
        {
            game->addMatter(TagetBuilding->getUserDestroyResources());
            resetInterfaceBuilding();
        }
        return;
    }
    if (aInterfaceBuilding->getButtonRepairRect().contains(event->pos()))
    {
        Building* TagetBuilding = dynamic_cast<Building*>(aInterfaceBuilding->target);
        if (TagetBuilding && TagetBuilding->isBroken()==false)
        {
            TagetBuilding->repair();
        }
        return;
    }
    if (aInterfaceBuilding->getButtonSwitchStatusRect().contains(event->pos()))
    {
        Building* TagetBuilding = dynamic_cast<Building*>(aInterfaceBuilding->target);
        if (TagetBuilding && TagetBuilding->isBroken()==false)
        {
            if(TagetBuilding->isDisabled())
            {
                TagetBuilding->setDisabledState(false);
            }
            else
            {
                TagetBuilding->setDisabledState(true);
            }
        }
        return;
    }
    if (aInterfaceBuilding->getButtonUpgradeRect().contains(event->pos()))
    {
        Building* TagetBuilding = dynamic_cast<Building*>(aInterfaceBuilding->target);
        if (TagetBuilding && TagetBuilding->isBroken()==false)
        {
            if (TagetBuilding->getUpgradeCost() < game->getCurrentMatter())
            {
                TagetBuilding->upgrade();
            }

        }
        return;
    }

    for (Obstacle* obstacle : *obstacles)
    {
        Building* building = dynamic_cast<Building*>(obstacle);
        if (!building || building->isBroken())
            continue;

        QRect buildingRect(obstacle->getX(), obstacle->getY(), obstacle->getWidth(), obstacle->getHeight());

        if (buildingRect.contains(event->pos()))
        {
            if(getInterfaceBuilding()->target==obstacle)
            {
                getInterfaceBuilding()->target=nullptr;
            }
            else
            {
                getInterfaceBuilding()->target=obstacle;
            }


            return;
        }
    }

    // Si on clique sur une icône de bâtiment
    for (const BuildingIcon &icon : buildingIcons) {
        if (icon.zone.contains(event->pos())) {
            isDragging = true;
            draggedPixmap = icon.image;

            // Définir la taille selon le type de bâtiment
            int scaleX, scaleY;

            if (icon.type == GIGALASER) {
                // Utiliser la taille réelle du GigaLaser
                scaleX = 60;
                scaleY = 80;
            } else {
                // Taille standard pour les autres bâtiments
                scaleX = 40;
                scaleY = 40;
            }

            draggedType = icon.type;
            draggedPixmap = icon.image.scaled(scaleX, scaleY, Qt::KeepAspectRatio, Qt::SmoothTransformation);

            currentMousePos = event->pos();
            update();
            getInterfaceBuilding()->target=nullptr;
            return;
        }
    }

    // Sinon, si on a un bâtiment en main, on essaie de le poser
    if (isDragging) {
        QPoint dropPos = event->pos();
        bool success = false;

        // Calculer l'offset selon la taille du bâtiment
        int offsetX, offsetY;
        if (draggedType == GIGALASER) {
            offsetX = 30; // 60/2
            offsetY = 40; // 80/2
        } else {
            offsetX = 20; // 40/2
            offsetY = 20; // 40/2
        }

        //choisir l'orientation
        if(draggedType == CANNON or draggedType==MINIGUN or draggedType==GIGALASER)
        {
            success = game->build(draggedType, dropPos.x() - offsetX, dropPos.y() - offsetY, orientation);
        }
        else
        {
            success = game->build(draggedType, dropPos.x() - offsetX, dropPos.y() - offsetY);
        }

        if (!success) {
            qDebug() << "Impossible de placer le bâtiment à la position ("
                     << dropPos.x() << ", " << dropPos.y() << ")";
        } else {
            isDragging = false; // On a placé le bâtiment
            update();
        }
    }
    // si on click n
    getInterfaceBuilding()->target=nullptr;

    //reset de l'orientation
    orientation = UP;
}



void GameDisplay::keyPressEvent(QKeyEvent *event)
{
    QPainter painter;
    if (event->key() == Qt::Key_Escape && isDragging)
    {
        isDragging = false;
        update();
    }

    if(event->key() == Qt::Key_R && isDragging
        and (draggedType == CANNON or draggedType == MINIGUN or draggedType == GIGALASER ))
    {
        orientation = static_cast<Orientation>((orientation + 1) % 4); // UP → RIGHT → DOWN → LEFT
        update();
        return;
    }

    interfaceBuilding* ib = getInterfaceBuilding();
    if (ib && ib->target)
    {
        Building* TagetBuilding = dynamic_cast<Building*>(ib->target);
        if (!TagetBuilding) return;

        switch (event->key())
        {
        case Qt::Key_1:
        case Qt::Key_Ampersand:
            game->addMatter(TagetBuilding->getUserDestroyResources());
            resetInterfaceBuilding();
            break;
        case Qt::Key_2:
        case Qt::Key_Eacute:
            TagetBuilding->repair();
            break;
        case Qt::Key_3:
        case Qt::Key_QuoteDbl:
            if(TagetBuilding->isDisabled())
            {
                TagetBuilding->setDisabledState(false);
            }
            else
            {
                TagetBuilding->setDisabledState(true);
            }
            break;
        case Qt::Key_4 :
        case Qt::Key_Apostrophe:
            if (TagetBuilding->getUpgradeCost() < game->getCurrentMatter())
            {
                TagetBuilding->upgrade();
            }
            break;
        default:
            break;
        }



    }
}


void GameDisplay::mouseMoveEvent(QMouseEvent *event)
{
    currentMousePos = event->pos();
    update();

    // Vérifier si la souris est au-dessus d'un des rectangles de l'interface de construction
    interfaceBuilding *aInterfaceBuilding = getInterfaceBuilding();
    if (aInterfaceBuilding && aInterfaceBuilding->target) {
        if (aInterfaceBuilding->getButtonDestroyRect().contains(event->pos()))
        {
            aInterfaceBuilding->setMousePointRect( 0 );
        }
        else if (aInterfaceBuilding->getButtonRepairRect().contains(event->pos()))
        {
            aInterfaceBuilding->setMousePointRect( 1 );
        }
        else if (aInterfaceBuilding->getButtonSwitchStatusRect().contains(event->pos()))
        {
            aInterfaceBuilding->setMousePointRect( 2 );
        }
        else if (aInterfaceBuilding->getButtonUpgradeRect().contains(event->pos()))
        {
            aInterfaceBuilding->setMousePointRect( 3 );
        }
        else
        {
            aInterfaceBuilding->setMousePointRect( -1 );
        }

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
            wall* wall_ptr = dynamic_cast<wall*>(obstacle);
            Minigun* Minigun_ptr = dynamic_cast<Minigun*>(obstacle);
            GigaLaser* GigaLaser_ptr = dynamic_cast<GigaLaser*>(obstacle);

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
            else if (wall_ptr)
            {
                path = ":/images/batiments/wall.png";
            }
            else if (Minigun_ptr)
            {
                path = ":/images/batiments/minigun.png";
            }
            else if (GigaLaser_ptr)
            {
                path =":/images/batiments/GigaLaser.png";
            }
            else
            {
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

                // Mise à l'échelle de l'image
                QPixmap scaled = buildingImg.scaled(obstacle->getWidth(), obstacle->getHeight(), Qt::KeepAspectRatio, Qt::SmoothTransformation);

                // Calcul de la position pour centrer l'image mise à l'échelle
                qreal imageX = obstacle->getX() + (obstacle->getWidth() - scaled.width()) / 2.0;
                qreal imageY = obstacle->getY() + (obstacle->getHeight() - scaled.height()) / 2.0;

                // Dessiner le rectangle de fond
                painter->setBrush(QColor(0, 0, 0, 128));
                painter->drawRect(obstacle->getX(), obstacle->getY(), obstacle->getWidth(), obstacle->getHeight());

                // Dessiner l'image centrée
                painter->drawPixmap(imageX, imageY, scaled);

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
            if(!enemy->isAttacking())
            {
                QPixmap buildingImg(":/images/ennemie/soldat.png");
                if (!buildingImg.isNull())
                {
                    QPixmap scaled = buildingImg.scaled(enemy->getWidth(), enemy->getHeight(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
                    painter->drawPixmap(enemy->getX(), enemy->getY(), scaled);
                }
                else
                {
                    //dessine un carré si image manquante
                    painter->setBrush(Qt::red);
                    painter->drawRect(enemy->getX(), enemy->getY(), enemy->getWidth(), enemy->getHeight());
                }
            }
            else
            {
                // animation enemy qui tape
                painter->setBrush(QColor(255, 0, 0, 191));
                painter->drawRect(enemy->getTargetBuilding()->getX(), enemy->getTargetBuilding()->getY(), enemy->getTargetBuilding()->getWidth(), enemy->getTargetBuilding()->getHeight());
            }

            double enemyCenterX = enemy->getX() + enemy->getWidth() / 2.0;
            double enemyCenterY = enemy->getY() + enemy->getHeight() / 2.0;

            // Calcul de la distance avec la souris
            double dx = currentMousePos.x() - enemyCenterX;
            double dy = currentMousePos.y() - enemyCenterY;
            double distance = std::sqrt(dx * dx + dy * dy);

            if (distance < 50.0)
            {
                double ratio = enemy->getPercentHp();
                if (ratio <= 0) return;
                int enemyX = enemy->getX();
                int enemyY = enemy->getY();
                int enemyW = enemy->getWidth();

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
                painter->save();
                painter->setPen(Qt::NoPen);
                painter->setBrush(Qt::green);
                painter->drawRect(barX, barY, greenWidth, barHeight);
                painter->restore();

                // Barre rouge (vie perdue)
                painter->save();
                painter->setPen(Qt::NoPen);
                painter->setBrush(Qt::red);
                painter->drawRect(barX + greenWidth, barY, redWidth, barHeight);
                painter->restore();
            }

        }
    }
}

interfaceBuilding* GameDisplay::getInterfaceBuilding()
{
    return theInterfaceBuilding;
}

void GameDisplay::resetInterfaceBuilding()
{
    theInterfaceBuilding->target=nullptr;
}
