#include "maindisplay.h"

class OptionsMenu;

/**
 * @brief Constructs the MainDisplay widget.
 *
 * Initializes the main window, sets title and maximum size,
 * creates and initializes the QStackedWidget with all screens,
 * and sets up the main layout.
 *
 * @param parent Pointer to the parent QWidget.
 */
MainDisplay::MainDisplay(QWidget *parent): QWidget(parent) {
    setWindowTitle("Mars Survivor");
    setMaximumSize(1080, 720);
    previous = 0;

    screens = new QStackedWidget(this);
    screens->addWidget(new HomeMenu(this));
    screens->addWidget(new CreditsMenu(this));
    screens->addWidget(new OptionsMenu(this));
    screens->addWidget(new Leaderboard(this));
    screens->addWidget(new GameDisplay(this));
    screens->addWidget(new VictoryScreen(this));
    screens->addWidget(new GameOverScreen(this));
    screens->setCurrentIndex(0);

    layout = new QVBoxLayout(this);
    layout->addWidget(screens);
}

/**
 * @brief Destructor.
 *
 * Deletes all widgets managed by the QStackedWidget
 * and then deletes the QStackedWidget itself.
 */
MainDisplay::~MainDisplay() {
    while (screens->count() > 0) {
        QWidget *w = screens->widget(0);
        screens->removeWidget(w);
        delete w;
    }
    delete screens;
}

/**
 * @brief Navigates back to the previously viewed screen.
 *
 * Only one previous screen index is stored.
 * Calling this repeatedly has no further effect.
 */
void MainDisplay::goToPrevious() {
    screens->setCurrentIndex(previous);
}

/**
 * @brief Shows the home screen.
 */
void MainDisplay::goToHome() {
    previous = screens->currentIndex();
    screens->setCurrentIndex(0);
}

/**
 * @brief Shows the credits screen.
 */
void MainDisplay::goToCredits() {
    previous = screens->currentIndex();
    screens->setCurrentIndex(1);
}

/**
 * @brief Shows the options and controls screen.
 */
void MainDisplay::goToOptions() {
    previous = screens->currentIndex();
    screens->setCurrentIndex(2);
}

/**
 * @brief Shows the leaderboard screen.
 */
void MainDisplay::goToLeaderboard () {
    previous = screens->currentIndex();
    screens->setCurrentIndex(3);
}

/**
 * @brief Shows and starts the game screen.
 *
 * Starts the game logic and drawing process.
 */
void MainDisplay::goToGame() {
    previous = screens->currentIndex();
    screens->setCurrentIndex(4);
    GameDisplay *gd = dynamic_cast<GameDisplay *>(screens->widget(4));
    gd->getGame()->startGame();
    gd->startDrawing();
}

/**
 * @brief Shows the victory screen.
 *
 * Ends game timers and drawing,
 * then displays the player's score and time on the victory screen.
 */
void MainDisplay::goToVictory() {
    previous = screens->currentIndex();
    screens->setCurrentIndex(5);
    GameDisplay *gd = dynamic_cast<GameDisplay *>(screens->widget(4));
    gd->getGame()->endTimers();
    gd->stopDrawing();
    VictoryScreen *vs = dynamic_cast<VictoryScreen *>(screens->widget(5));
    vs->setValues(gd->getGame()->getGameScore(), gd->getGame()->getGameTime());
}

/**
 * @brief Shows the game over screen.
 *
 * Ends game timers and drawing,
 * then displays the player's score and time on the game over screen.
 */
void MainDisplay::goToGameOver() {
    previous = screens->currentIndex();
    screens->setCurrentIndex(6);
    GameDisplay *gd = dynamic_cast<GameDisplay *>(screens->widget(4));
    gd->getGame()->endTimers();
    gd->stopDrawing();
    GameOverScreen *gos = dynamic_cast<GameOverScreen *>(screens->widget(6));
    gos->setValues(gd->getGame()->getGameScore(), gd->getGame()->getGameTime());
}
