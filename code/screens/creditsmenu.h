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

private slots:
    void onScoreboardClicked();  // Slot pour le bouton "Tableau des scores"
    void onQuitClicked();        // Slot pour le bouton "Quitter"

private:
    Ui::CreditsMenu *ui;
    MainDisplay* display;
};

#endif // CREDITSMENU_H
