#ifndef CREDITSMENU_H
#define CREDITSMENU_H

#include "screens/maindisplay.h"
#include <QWidget>

namespace Ui {
class CreditsMenu;
}

class CreditsMenu : public QWidget
{
    Q_OBJECT

public:
    explicit CreditsMenu(MainDisplay* parent = nullptr);
    ~CreditsMenu();

private:
    Ui::CreditsMenu *ui;
    MainDisplay* display;

};

#endif // CREDITSMENU_H
