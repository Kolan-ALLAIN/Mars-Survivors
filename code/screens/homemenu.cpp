#include "homemenu.h"
#include "ui_homemenu.h"

HomeMenu::HomeMenu(QWidget *parent): QWidget(parent), ui(new Ui::HomeMenu) {
    ui->setupUi(this);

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
    this->setStyleSheet("background-image: url(:/images/PlaneteMars.png);"
                        "background-position: center;"
                        "background-repeat: no-repeat;"
                        "background-attachment: fixed;");

    // Rendre tous les enfants transparents (labels, boutons, etc.)
    QList<QLabel*> labels = this->findChildren<QLabel*>();
    for (QLabel* label : labels) {
        label->setAttribute(Qt::WA_TranslucentBackground);
        label->setStyleSheet("background: transparent;");
    }

    connect(ui->btnPlay, SIGNAL(clicked(bool)), parent, SLOT(goToGame()));
    connect(ui->btnCredits, SIGNAL(clicked(bool)), parent, SLOT(goToCredits()));
    connect(ui->btnOptions, SIGNAL(clicked(bool)), parent, SLOT(goToOptions()));
    connect(ui->btnLeaderboard, SIGNAL(clicked(bool)), parent, SLOT(goToLeaderboard()));
    connect(ui->btnQuit, SIGNAL(clicked(bool)), parent, SLOT(close()));
}

HomeMenu::~HomeMenu() {
    delete ui;
}
