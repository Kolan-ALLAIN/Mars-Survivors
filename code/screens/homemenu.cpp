#include "homemenu.h"
#include "ui_homemenu.h"

/**
 * @brief Constructor for the HomeMenu widget.
 *
 * Sets up the UI, applies a consistent style to all QPushButton children,
 * makes all QLabel children backgrounds transparent, and connects button
 * signals to the appropriate slots in the parent widget.
 *
 * @param parent Pointer to the parent QWidget, usually the main window.
 */
HomeMenu::HomeMenu(QWidget *parent): QWidget(parent), ui(new Ui::HomeMenu) {
    ui->setupUi(this);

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

    // Apply style to all QPushButtons in this widget
    QList<QPushButton*> buttons = this->findChildren<QPushButton*>();
    for (QPushButton* button : buttons) {
        button->setStyleSheet(buttonStyle);
    }

    // Make all QLabel children backgrounds transparent
    QList<QLabel*> labels = this->findChildren<QLabel*>();
    for (QLabel* label : labels) {
        label->setAttribute(Qt::WA_TranslucentBackground);
        label->setStyleSheet("background: transparent;");
    }

    // Connect buttons to parent slots for navigation or actions
    connect(ui->btnPlay, SIGNAL(clicked(bool)), parent, SLOT(goToGame()));
    connect(ui->btnCredits, SIGNAL(clicked(bool)), parent, SLOT(goToCredits()));
    connect(ui->btnOptions, SIGNAL(clicked(bool)), parent, SLOT(goToOptions()));
    connect(ui->btnLeaderboard, SIGNAL(clicked(bool)), parent, SLOT(goToLeaderboard()));
    connect(ui->btnQuit, SIGNAL(clicked(bool)), parent, SLOT(close()));
}

/**
 * @brief Destructor.
 *
 * Deletes the UI pointer.
 */
HomeMenu::~HomeMenu() {
    delete ui;
}

/**
 * @brief Paint event handler to draw the background image.
 *
 * Overrides QWidget's paintEvent to draw a background image scaled
 * to the widget size while keeping the aspect ratio.
 *
 * @param event Paint event (unused directly).
 */
void HomeMenu::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    QPixmap background(":/images/PlaneteMars.png");

    if (!background.isNull()) {
        QPixmap scaled = background.scaled(size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        painter.drawPixmap(0, 0, scaled);
    }

    QWidget::paintEvent(event);
}
