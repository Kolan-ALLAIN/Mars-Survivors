#ifndef MAINDISPLAY_H
#define MAINDISPLAY_H

#include <QWidget>

class MainDisplay: public QWidget {
    Q_OBJECT

    public:
        MainDisplay(QWidget *parent = nullptr);
        ~MainDisplay();
};

#endif // MAINDISPLAY_H
