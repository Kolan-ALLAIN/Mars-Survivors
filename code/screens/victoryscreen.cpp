#include "victoryscreen.h"
#include "ui_victoryscreen.h"

/**
 * @brief Constructor of VictoryScreen.
 *
 * Initializes the UI, sets default values for score and time,
 * configures LCD display styles, button styles, and connects signals.
 *
 * @param parent Parent widget pointer.
 */
VictoryScreen::VictoryScreen(QWidget *parent): QWidget(parent), ui(new Ui::VictoryScreen) {
    ui->setupUi(this);
    score = 0;
    time = 0.0;
    alreadyAdded = false;

    // Database instance for leaderboard management
    d = new Database();

    QPalette lcdPalette;
    lcdPalette.setColor(QPalette::Window, Qt::black);         // Black background
    lcdPalette.setColor(QPalette::WindowText, Qt::white);     // White text for LCD

    for (QLCDNumber* lcd : {ui->lcdScore, ui->lcdTime}) {
        lcd->setAutoFillBackground(true);                     // Apply palette
        lcd->setPalette(lcdPalette);
        lcd->setSegmentStyle(QLCDNumber::Flat);               // Flat segment style
        lcd->setFrameStyle(QFrame::Box | QFrame::Plain);      // Black box frame
        lcd->setLineWidth(2);                                  // Frame thickness
    }

    // Button style sheet with orange theme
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
        background-color: rgba(255, 165, 0, 0.6); /* lighter orange pressed */
    }
    )";

    QList<QPushButton*> buttons = this->findChildren<QPushButton*>();
    for (QPushButton* button : buttons) {
        button->setStyleSheet(buttonStyle);
    }

    QList<QLabel*> labels = this->findChildren<QLabel*>();
    for (QLabel* label : labels) {
        label->setStyleSheet("background-color: rgba(255, 255, 255, 0);"); // transparent background
    }

    // Connect buttons to corresponding slots
    // connect(ui->btnAddLeaderboard, SIGNAL(clicked(bool)), this, SLOT(addToLeaderboard())); // alternative syntax
    connect(ui->btnSeeLeaderboard, SIGNAL(clicked(bool)), parent, SLOT(goToLeaderboard()));
    connect(ui->btnHome, SIGNAL(clicked(bool)), parent, SLOT(goToHome()));
    connect(ui->btnAddLeaderboard, &QPushButton::clicked, this, &VictoryScreen::addToLeaderboard);
}

/**
 * @brief Destructor.
 *
 * Cleans up the UI pointer.
 */
VictoryScreen::~VictoryScreen() {
    delete ui;
}

/**
 * @brief Set the score and time values to display.
 *
 * Updates the LCD displays with the final score and elapsed time.
 * Resets the flag to allow leaderboard addition.
 *
 * @param newScore Final player score.
 * @param newTime Time taken to complete the game.
 */
void VictoryScreen::setValues(int newScore, double newTime) {
    score = newScore;
    ui->lcdScore->display(score);
    time = newTime;
    ui->lcdTime->display(time);
    alreadyAdded = false;
}

/**
 * @brief Paint the widget background.
 *
 * Overrides QWidget paintEvent to draw a custom background image,
 * scaled to fill the widget area while preserving aspect ratio.
 *
 * @param event Paint event.
 */
void VictoryScreen::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    QPixmap background(":/images/backgroundVictoire.png");

    if (!background.isNull()) {
        QPixmap scaled = background.scaled(size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        painter.drawPixmap(0, 0, scaled);
    }

    QWidget::paintEvent(event);
}

/**
 * @brief Add the current score and time to the leaderboard database.
 *
 * Inserts the player's name, score, and time into the leaderboard
 * if not already added and if the player name is not empty.
 * Provides UI feedback by disabling the button and changing its text.
 */
void VictoryScreen::addToLeaderboard() {
    if (!alreadyAdded && !ui->inputName->text().isEmpty()) {
        d->insertScoreandTime(ui->inputName->text(), score, time);
        alreadyAdded = true;

        // Visual feedback
        ui->btnAddLeaderboard->setEnabled(false);
        ui->btnAddLeaderboard->setText("Added!");

        qDebug() << "Score added for:" << ui->inputName->text();
    }
    else if (ui->inputName->text().isEmpty()) {
        qDebug() << "Empty name, cannot add to leaderboard";
        // Optional: display user message
    }
    else {
        qDebug() << "Already added for this game";
    }
}
