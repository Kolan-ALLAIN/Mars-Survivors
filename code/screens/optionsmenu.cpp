#include "optionsmenu.h"
#include "ui_optionsmenu.h"
#include "maindisplay.h"

OptionsMenu::OptionsMenu(MainDisplay *parent)
    : QWidget(parent)
    , ui(new Ui::OptionsMenu)
{
    ui->setupUi(this);

    QString buttonStyle = R"(
    QPushButton {
        border: 2px solid orange;
        background-color: rgb(255, 165, 0); /* orange normal */
        color: white;
        padding: 6px 12px;
        font-size: 14px;
    }

    QPushButton:hover {
        background-color: white; /* fond blanc au survol */
        color: rgb(255, 165, 0);  /* texte orange au survol */
        border: 2px solid rgb(255, 165, 0); /* garde la bordure orange */
    }

    QPushButton:pressed {
        background-color: rgba(255, 165, 0, 0.6); /* orange plus clair pressé */
    }
    )";

    QList<QPushButton*> buttons = this->findChildren<QPushButton*>();
    for (QPushButton* button : buttons) {
        button->setStyleSheet(buttonStyle);
    }

    // Connexion des signaux et slots
    connect(ui->pushButtonQuitte, SIGNAL(clicked(bool)), parent, SLOT(goToPrevious()));
}

OptionsMenu::~OptionsMenu() {
    delete ui;
}
