#ifndef GAMEDISPLAY_H
#define GAMEDISPLAY_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
    class GameDisplay;
}
QT_END_NAMESPACE

class GameDisplay: public QWidget {
    Q_OBJECT

    private:
        Ui::GameDisplay *ui;

    public:
        GameDisplay(QWidget *parent = nullptr);
        ~GameDisplay();
};

#endif // GAMEDISPLAY_H
