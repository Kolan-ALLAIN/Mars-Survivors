#ifndef HOMEMENU_H
#define HOMEMENU_H

#include <QWidget>
#include <QDebug>
#include "screens/maindisplay.h"

QT_BEGIN_NAMESPACE
namespace Ui {
    class HomeMenu;
}
QT_END_NAMESPACE


class HomeMenu: public QWidget {
    Q_OBJECT

    private:
        Ui::HomeMenu *ui;

    protected:
        void paintEvent(QPaintEvent *event) override;

    public:
        HomeMenu(QWidget *parent = nullptr);
        ~HomeMenu();
};

#endif // HOMEMENU_H
