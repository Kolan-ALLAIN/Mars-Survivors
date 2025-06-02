#include "optionsmenu.h"
#include "ui_optionsmenu.h"
#include "maindisplay.h"

OptionsMenu::OptionsMenu(MainDisplay *parent)
    : QWidget(parent)
    , ui(new Ui::OptionsMenu)
    ,display(parent)
{
    ui->setupUi(this);
    setWindowTitle("Mars Survivor - Option");


    //connect(ui->pushButtonScore, &QPushButton::clicked, display, &MainDisplay::goToLeaderboard);
    //connect(ui->pushButtonQuitte, &QPushButton::clicked, display, &MainDisplay::goToHome);

    connect(ui->pushButtonScore, SIGNAL(clicked()), display, SLOT(display->goToLeaderboard()));
    connect(ui->pushButtonQuitte, SIGNAL(clicked()), display, SLOT(display->goToHome()));


}

OptionsMenu::~OptionsMenu()
{
    delete ui;
}


