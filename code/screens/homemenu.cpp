#include "homemenu.h"
#include "ui_homemenu.h"

HomeMenu::HomeMenu(QWidget *parent): QWidget(parent), ui(new Ui::HomeMenu) {
    ui->setupUi(this);

    connect(ui->btnPlay, SIGNAL(clicked(bool)), parent, SLOT(goToGame()));
    connect(ui->btnCredits, SIGNAL(clicked(bool)), parent, SLOT(goToCredits()));
    connect(ui->btnOptions, SIGNAL(clicked(bool)), parent, SLOT(goToOptions()));
    connect(ui->btnLeaderboard, SIGNAL(clicked(bool)), parent, SLOT(goToLeaderboard()));
    connect(ui->btnQuit, SIGNAL(clicked(bool)), parent, SLOT(close()));
}

HomeMenu::~HomeMenu() {
    delete ui;
}
