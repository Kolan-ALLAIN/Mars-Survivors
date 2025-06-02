#ifndef HOMEMENU_H
#define HOMEMENU_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
    class HomeMenu;
}
QT_END_NAMESPACE


class HomeMenu: public QWidget {
    Q_OBJECT

    private:
        Ui::HomeMenu *ui;

    public:
        HomeMenu(QWidget *parent = nullptr);
};

#endif // HOMEMENU_H
