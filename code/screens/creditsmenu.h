#ifndef CREDITSMENU_H
#define CREDITSMENU_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
    class CreditsMenu;
}
QT_END_NAMESPACE

class CreditsMenu: public QWidget {
    Q_OBJECT

    private:
        Ui::CreditsMenu *ui;

    public:
        explicit CreditsMenu(QWidget* parent = nullptr);
        ~CreditsMenu();
};

#endif // CREDITSMENU_H
