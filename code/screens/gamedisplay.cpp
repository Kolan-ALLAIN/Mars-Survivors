#include "gamedisplay.h"
#include "ui_gamedisplay.h"
#include "building/building.h" // For BuildingType::CANNON enum
#include "building/obstacle.h"     // For Obstacle* type and its getters (getX, getY, etc.)

GameDisplay::GameDisplay(QWidget* parent): QWidget(parent), ui(new Ui::GameDisplay) {
    ui->setupUi(this);

    game = new Game();

    connect(game, SIGNAL(playerWon()), parent, SLOT(goToVictory()));
    connect(game, SIGNAL(playerLost()), parent, SLOT(goToGameOver()));
    connect(ui->pushButton_2, SIGNAL(clicked(bool)), parent, SLOT(goToGameOver()));

    // Spawn a soldier via the Game class instance
    game->spawnSoldier(100, 150); // Example position for the soldier
    game->spawnSoldier(150, 250); // Spawn another one for testing
    game->spawnSoldier(200, 100);
    game->spawnSoldier(1000, 250);


    // Build a cannon
    // Parameters: type, x, y, width, height
    game->build(CANNON, 50, 50, 40, 40);
    game->build(CANNON, 300, 150, 40, 40);

    // Start the game logic (which includes enemy updates)
    game->startGame();
}

GameDisplay::~GameDisplay() {
    delete ui;
    delete game;
}

Game *GameDisplay::getGame() {
    return game;
}

int GameDisplay::getScore() {
    if (game) {
        return game->getGameScore(); // Get score from the game instance
    }
    return 0;
}

void GameDisplay::draw() {}

void GameDisplay::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);

    QPainter painter(this);

    // Background
    painter.fillRect(rect(), QColorConstants::Svg::orange);

    if (!game) return;

    // Draw Enemies
    painter.setBrush(Qt::green); // Color for soldiers
    std::vector<Enemy*> currentEnemies = game->getEnemies();
    for (Enemy* enemy : currentEnemies) {
        if (enemy) {
            painter.drawRect(static_cast<int>(enemy->getX()),
                             static_cast<int>(enemy->getY()),
                             enemy->getW(),
                             enemy->getH());
        }
    }

    // Draw Obstacles (including Cannons)
    painter.setBrush(Qt::blue); // Color for cannons/obstacles
    std::vector<Obstacle*> currentObstacles = game->getObstacles();
    for (Obstacle* obs : currentObstacles) {
        if (obs) {
            // Here we assume Obstacle has getX(), getY(), getW(), getH()
            // These should be public methods in the Obstacle class (or its accessible base).
            painter.drawRect(static_cast<int>(obs->getX()),
                             static_cast<int>(obs->getY()),
                             obs->getWidth(),
                             obs->getHeight());
            }
        }
}
    // To ensure continuous updates visually if game logic changes:
    // You might want to call this->update() at the end of game->gameLoop()
    // or have game emit a signal that GameDisplay connects to, calling this->update().
    // For now, Qt's event loop and the timer in Game should handle repaints.
