#include "optionsmenu.h"
#include "ui_optionsmenu.h"
#include "maindisplay.h"

/**
 * @brief Constructs the OptionsMenu widget.
 *
 * Sets up the UI, applies the consistent orange button style,
 * and connects the Quit button to go back to the previous screen.
 *
 * @param parent Pointer to the MainDisplay parent widget.
 */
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
        background-color: white; /* white background on hover */
        color: rgb(255, 165, 0);  /* orange text on hover */
        border: 2px solid rgb(255, 165, 0); /* keep orange border */
    }

    QPushButton:pressed {
        background-color: rgba(255, 165, 0, 0.6); /* lighter orange when pressed */
    }
    )";

    QList<QPushButton*> buttons = this->findChildren<QPushButton*>();
    for (QPushButton* button : buttons) {
        button->setStyleSheet(buttonStyle);
    }

    // Connect Quit button to go back to the previous screen
    connect(ui->pushButtonQuitte, SIGNAL(clicked(bool)), parent, SLOT(goToPrevious()));
}

/**
 * @brief Destructor.
 *
 * Deletes the UI pointer.
 */
OptionsMenu::~OptionsMenu() {
    delete ui;
}
