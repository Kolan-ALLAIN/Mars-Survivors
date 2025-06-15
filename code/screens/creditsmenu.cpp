#include "creditsmenu.h"
#include "maindisplay.h"
#include "ui_creditsmenu.h"

/**
 * @class CreditsMenu
 * @brief Widget displaying the credits menu with styled buttons.
 */
CreditsMenu::CreditsMenu(QWidget *parent) : QWidget(parent), ui(new Ui::CreditsMenu) {
    ui->setupUi(this);

    // Style for buttons: orange border and background, white text; invert colors on hover
    QString buttonStyle = R"(
    QPushButton {
        border: 2px solid orange;
        background-color: rgb(255, 165, 0); /* normal orange */
        color: white;
        padding: 6px 12px;
        font-size: 14px;
    }

    QPushButton:hover {
        background-color: white; /* white background on hover */
        color: rgb(255, 165, 0);  /* orange text on hover */
        border: 2px solid rgb(255, 165, 0); /* keep orange border */
    }

    QPushButton:pressed {
        background-color: rgba(255, 165, 0, 0.6); /* lighter orange when pressed */
    }
    )";

    // Apply the style to all QPushButton children of this widget
    QList<QPushButton*> buttons = this->findChildren<QPushButton*>();
    for (QPushButton* button : buttons) {
        button->setStyleSheet(buttonStyle);
    }

    // Connect the quit button clicked signal to the parent's goToPrevious() slot
    connect(ui->btnQuit, SIGNAL(clicked(bool)), parent, SLOT(goToPrevious()));
}

/**
 * @brief Destructor to clean up the UI object.
 */
CreditsMenu::~CreditsMenu() {
    delete ui;
}
