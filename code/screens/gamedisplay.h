#ifndef GAMEDISPLAY_H
#define GAMEDISPLAY_H

#include <QWidget>

class MainDisplay;

namespace Ui {
class GameDisplay;
}

class GameDisplay : public QWidget
{
    Q_OBJECT

public:
    explicit GameDisplay(MainDisplay *parent = nullptr);
    ~GameDisplay();

private:
    Ui::GameDisplay *ui;

};

#endif // GAMEDISPLAY_H
