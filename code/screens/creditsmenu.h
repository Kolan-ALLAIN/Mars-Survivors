#ifndef CREDITSMENU_H
#define CREDITSMENU_H

#include <QWidget>

// Forward declaration
class MainDisplay;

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
};

#endif // CREDITSMENU_H
