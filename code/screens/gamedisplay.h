#ifndef GAMEDISPLAY_H
#define GAMEDISPLAY_H

#include <QWidget>
#include <QPainter>
#include <QDrag>
#include <QMimeData>
#include <QMouseEvent>
#include <QDropEvent>
#include <QDragEnterEvent>
#include <QPixmap>

#include "game.h"



QT_BEGIN_NAMESPACE
namespace Ui {
    class GameDisplay;
}
QT_END_NAMESPACE

struct BuildingIcon {
    QRect zone;
    QPixmap image;
    BuildingType type;
};


class GameDisplay: public QWidget {
    Q_OBJECT

    private:
        Ui::GameDisplay *ui;
        Game *game;
        void paintEvent(QPaintEvent *event) override;
        // void dragEnterEvent(QDragEnterEvent *event) override;
        void mouseMoveEvent(QMouseEvent *event) override;
        void mousePressEvent(QMouseEvent *event) override;
        void keyPressEvent(QKeyEvent *event) override;
        void initializeBuildingIcons();
        QTimer *timer;
        QList<BuildingIcon> buildingIcons;
        bool isDragging = false;
        QPoint currentMousePos;
        QPixmap draggedPixmap;
        QPoint dragOffset;
        BuildingType draggedType;
        Orientation orientation = UP;

        interfaceBuilding * theInterfaceBuilding = new interfaceBuilding;


    public:
        GameDisplay(QWidget *parent = nullptr);
        ~GameDisplay();
        Game *getGame();
        void startDrawing();
        void stopDrawing();
        interfaceBuilding* getInterfaceBuilding();
        void resetInterfaceBuilding();

    public slots:
        void init();
        void draw();
        void drawGround(QPainter *painter);
        void drawInterface(QPainter *painter);
        void drawBuildings(QPainter *painter);
        void drawProjectiles(QPainter *painter);
        void drawEnemy(QPainter *painter);
        void drawInterfaceBuilding(QPainter *painter);
        void updateInterfaceText();
};


#endif // GAMEDISPLAY_H
