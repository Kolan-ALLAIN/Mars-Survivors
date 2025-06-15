#include "gameoverscreen.h"
#include "ui_gameoverscreen.h"
#include "game.h"

/**
 * @brief Constructor for the GameOverScreen widget.
 *
 * Initializes the UI elements, sets up the styles for LCD displays, buttons,
 * and labels, and connects button signals to the parent's slots for navigation.
 *
 * @param parent Pointer to the parent QWidget, usually the main application window.
 */
GameOverScreen::GameOverScreen(QWidget *parent): QWidget(parent), ui(new Ui::GameOverScreen) {
    ui->setupUi(this);
    score = 0;
    time = 0.0;

    QPalette lcdPalette;
    lcdPalette.setColor(QPalette::Window, Qt::black);         // Black background
    lcdPalette.setColor(QPalette::WindowText, Qt::white);     // White digits

    // Apply the palette and style to the score and time LCD displays
    for (QLCDNumber* lcd : {ui->lcdScore, ui->lcdTime}) {
        lcd->setAutoFillBackground(true);
        lcd->setPalette(lcdPalette);
        lcd->setSegmentStyle(QLCDNumber::Flat);               // Flat style (modern and readable)
        lcd->setFrameStyle(QFrame::Box | QFrame::Plain);      // Black frame
        lcd->setLineWidth(2);                                 // Frame thickness
    }

    // CSS style for buttons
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

    // Apply button style to all QPushButtons in this widget
    QList<QPushButton*> buttons = this->findChildren<QPushButton*>();
    for (QPushButton* button : buttons) {
        button->setStyleSheet(buttonStyle);
    }

    // Set transparent background for all QLabel elements
    QList<QLabel*> labels = this->findChildren<QLabel*>();
    for (QLabel* label : labels) {
        label->setStyleSheet("background-color: rgba(255, 255, 255, 0);");
    }

    // Connect buttons to the parent's slots for navigation
    connect(ui->btnSeeLeaderboard, SIGNAL(clicked(bool)), parent, SLOT(goToLeaderboard()));
    connect(ui->btnHome, SIGNAL(clicked(bool)), parent, SLOT(goToHome()));
}

/**
 * @brief Destructor.
 *
 * Cleans up the UI pointer.
 */
GameOverScreen::~GameOverScreen() {
    delete ui;
}

/**
 * @brief Sets the final score and time values to be displayed.
 *
 * This function updates the LCD displays to show the player's score and
 * the time taken to finish the game.
 *
 * @param newScore The score achieved by the player.
 * @param newTime The time taken by the player to complete the game.
 */
void GameOverScreen::setValues(int newScore, double newTime) {
    score = newScore;
    ui->lcdScore->display(newScore);
    time = newTime;
    ui->lcdTime->display(newTime);
}

/**
 * @brief Paint event handler to draw the background image.
 *
 * Overrides QWidget's paintEvent to draw a background image scaled
 * to the widget size, preserving the aspect ratio.
 *
 * @param event Paint event (not used directly).
 */
void GameOverScreen::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    QPixmap background(":/images/backgroundDefaite.png");

    // Draw the image scaled to the widget size (with smooth transformation)
    if (!background.isNull()) {
        QPixmap scaled = background.scaled(size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        painter.drawPixmap(0, 0, scaled);
    }

    QWidget::paintEvent(event);
}
