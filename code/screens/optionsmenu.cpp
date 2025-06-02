#include "optionsmenu.h"
#include "ui_optionsmenu.h"
#include "maindisplay.h"

OptionsMenu::OptionsMenu(MainDisplay *parent)
    : QWidget(parent)
    , ui(new Ui::OptionsMenu)
    //,display(parent)
{
    ui->setupUi(this);
    setWindowTitle("Mars Survivor - Option");


    // Connexion des signaux et slots
    connect(ui->pushButtonQuitte, SIGNAL(clicked(bool)), parent, SLOT(goToHome()));
    connect(ui->pushButtonScore, SIGNAL(clicked(bool)), parent, SLOT(goToLeaderboard()));
}

OptionsMenu::~OptionsMenu()
{
    delete ui;
}
