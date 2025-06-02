#include "optionsmenu.h"
#include "ui_optionsmenu.h"
#include "maindisplay.h"

OptionsMenu::OptionsMenu(MainDisplay *parent)
    : QWidget(parent)
    , ui(new Ui::OptionsMenu)
{
    ui->setupUi(this);
    setWindowTitle("Mars Survivor - Option");

    // Connexion des signaux et slots
    connect(ui->pushButtonQuitte, SIGNAL(clicked(bool)), parent, SLOT(goToPrevious()));
}

OptionsMenu::~OptionsMenu()
{
    delete ui;
}
