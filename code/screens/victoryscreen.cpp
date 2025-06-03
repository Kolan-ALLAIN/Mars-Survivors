#include "victoryscreen.h"
#include "ui_victoryscreen.h"

VictoryScreen::VictoryScreen(QWidget *parent): QWidget(parent), ui(new Ui::VictoryScreen) {
    ui->setupUi(this);
    score = 0;
    time = 0.0;
    alreadyAdded = false;

    QString buttonStyle = R"(
    QPushButton {
        border: 2px solid orange;
        background-color: rgba(255, 255, 255, 0.75);
        color: white;
        padding: 6px 12px;
        font-size: 14px;
    }
    QPushButton:hover {
        background-color: rgba(255, 165, 0, 30);  /* orange clair */
    }
    QPushButton:pressed {
        background-color: rgba(255, 165, 0, 80);  /* orange un peu plus vif */
    }
    )";

    QList<QPushButton*> buttons = this->findChildren<QPushButton*>();
    for (QPushButton* button : buttons) {
        button->setStyleSheet(buttonStyle);
    }
    // Appliquer une image de fond à tout le widget
    this->setStyleSheet("background-image: url(:/images/backgroundVictoire.png);"
                        "background-position: center;"
                        "background-repeat: no-repeat;"
                        "background-attachment: fixed;");

    // connect(ui->btnAddLeaderboard, SIGNAL(clicked(bool)), this, SLOT(addToLeaderboard()));
    connect(ui->btnSeeLeaderboard, SIGNAL(clicked(bool)), parent, SLOT(goToLeaderboard()));
    connect(ui->btnHome, SIGNAL(clicked(bool)), parent, SLOT(goToHome()));
}

VictoryScreen::~VictoryScreen() {
    delete ui;
}

void VictoryScreen::setValues(int newScore, double newTime) {
    score = newScore;
    ui->lcdScore->display(score);
    time = newTime;
    ui->lcdTime->display(time);
    alreadyAdded = false;
}
