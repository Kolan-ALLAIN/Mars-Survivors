#ifndef GAMEDISPLAY_H
#define GAMEDISPLAY_H

#include <QWidget>
#include <QPainter>
#include "game.h"
#include "enemies/soldier.h"
#include "enemies/enemies.h"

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

    public:
        GameDisplay(QWidget *parent = nullptr);
        ~GameDisplay();
        Game *getGame();
        int getScore();

    public slots:
        void draw();
};


#endif // GAMEDISPLAY_H
