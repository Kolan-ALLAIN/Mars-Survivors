#include "leaderboard.h"
#include "ui_leaderboard.h"

Leaderboard::Leaderboard(QWidget *parent): QDialog(parent), ui(new Ui::Leaderboard) {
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

    connect(ui->btnQuit, SIGNAL(clicked(bool)), parent, SLOT(goToPrevious()));
}

Leaderboard::~Leaderboard() {
    delete ui;
}
