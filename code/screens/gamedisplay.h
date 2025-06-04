#ifndef GAMEDISPLAY_H
#define GAMEDISPLAY_H

#include <QWidget>
#include <QPainter>
#include "game.h"

QT_BEGIN_NAMESPACE
namespace Ui {
    class GameDisplay;
}
QT_END_NAMESPACE

class GameDisplay: public QWidget {
    Q_OBJECT

    private:
        Ui::GameDisplay *ui;
        Game *game;
        void paintEvent(QPaintEvent *event) override;
        QTimer *timer;

    public:
        GameDisplay(QWidget *parent = nullptr);
        ~GameDisplay();
        Game *getGame();
        void startDrawing();
        void stopDrawing();

    public slots:
        void draw();
        void drawGround(QPainter *painter);
        void drawInterface(QPainter *painter);
        void drawBuildings(QPainter *painter);
        void drawProjectiles(QPainter *painter);
<<<<<<< HEAD
        void drawEnemies(QPainter *painter);
=======
        void drawEnemy(QPainter *painter);
>>>>>>> dev

};


#endif // GAMEDISPLAY_H
