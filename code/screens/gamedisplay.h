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
#include <utility>  // std::pair
#include "game.h"
#include <QPainterPath>

QT_BEGIN_NAMESPACE
namespace Ui {
    class GameDisplay;
}
QT_END_NAMESPACE


const int GRID_SIZE = 10;  ///< La taille des cases de la grille


struct BuildingIcon {
    QRect zone;
    QPixmap image;
    BuildingType type;
};

class CoordinateSystem {
    private:
        double zoom;
        int offsetX;
        int offsetY;

    public:
        CoordinateSystem();
        double getZoom();
        void modifyZoom(double modifier);
        void modifyScrollX(int modifier);
        void modifyScrollY(int modifier);
        double gameToScreenX(double x);
        double gameToScreenY(double y);
        double gameToScreenLength(double length);
        double screenToGameX(double x);
        double screenToGameY(double y);
        double screenToGameLength(double length);
        int gameSnapToGridX(double x);
        int gameSnapToGridY(double y);
        double screenSnapToGridX(double x);
        double screenSnapToGridY(double y);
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
        void wheelEvent(QWheelEvent *event) override;
        void initializeBuildingIcons();
        void setBuildingInformation();
        QTimer *timer;
        QList<BuildingIcon> buildingIcons;
        bool isDragging = false;
        QPoint currentMousePos;
        QPixmap draggedPixmap;
        QPoint dragOffset;
        BuildingType draggedType;
        CoordinateSystem co;
        Orientation orientation = UP;
        interfaceBuilding * theInterfaceBuilding = nullptr;
        QHash<QString, QPixmap> imageCache;
        QString msg = "";
        int barHeight;
        int barWidth;
        int x;
        int y;

    public:
        GameDisplay(QWidget *parent = nullptr);
        ~GameDisplay();
        Game *getGame();
        void startDrawing();
        void stopDrawing();
        interfaceBuilding* getInterfaceBuilding();
        void resetInterfaceBuilding();
        QRect hoveredIconZone;
        BuildingType hoveredBuildingType ;
        bool isHoveringIcon = false;
        void setMsg(QString m);

    public slots:
        void init();
        void draw();
        void drawGround(QPainter *painter);
        void drawGrid(QPainter *painter);
        void drawInterface(QPainter *painter);
        void drawBuildings(QPainter *painter);
        void drawProjectiles(QPainter *painter);
        void drawEnemies(QPainter *painter);
        void drawInterfaceBuilding(QPainter *painter);
        void updateInterfaceText();
        void drawInformationsBuilding(QPainter *painter, BuildingType type, const QRect& iconZone);
        QPixmap getCachedPixmap(QString path);

    signals:
        void requestGoToHome();

        void newChunkExplored(int chunkX, int chunkY);
};


#endif // GAMEDISPLAY_H
