#include "leaderboard.h"
#include "ui_leaderboard.h"

/**
 * @brief Constructs the Leaderboard dialog.
 *
 * Sets up the UI, applies stylesheet to all QPushButton children (including special style for the delete button),
 * initializes the database, refreshes the displayed data, and connects button signals to appropriate slots.
 *
 * @param parent Pointer to the parent QWidget.
 */
Leaderboard::Leaderboard(QWidget *parent): QDialog(parent), ui(new Ui::Leaderboard) {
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

    #btnDelete {
        border: 2px solid red;
        background-color: rgb(255, 0, 0); /* red */
        color: white;
        padding: 6px 12px;
        font-size: 14px;
    }

    #btnDelete:hover {
        background-color: white;
        color: red;
        border: 2px solid red;
    }

    #btnDelete:pressed {
        background-color: rgba(255, 0, 0, 0.6);
    }
)";

    QList<QPushButton*> buttons = this->findChildren<QPushButton*>();
    for (QPushButton* button : buttons) {
        button->setStyleSheet(buttonStyle);
    }

    d = new Database();
    refreshData();

    connect(ui->btnQuit, SIGNAL(clicked(bool)), parent, SLOT(goToPrevious()));
    connect(ui->btnDelete, &QPushButton::clicked, this, &Leaderboard::deleteLeaderboard);
}

/**
 * @brief Destructor.
 */
Leaderboard::~Leaderboard() {
    delete ui;
    delete d;
}

/**
 * @brief Refreshes the data shown in the score and time leaderboards.
 *
 * Opens the database, retrieves the current score and time models, and sets them on the UI tables.
 */
void Leaderboard::refreshData() {
    if (d->open()) {
        QSqlQueryModel *modelScore = d->getQueryModelScore();
        QSqlQueryModel *modelTime = d->getQueryModelTime();

        ui->tableScore->setModel(modelScore);
        ui->tableTime->setModel(modelTime);

        d->close();
    }
}

/**
 * @brief Handles the widget's show event.
 *
 * Calls the base class implementation and refreshes the leaderboard data when the dialog is shown.
 *
 * @param event Pointer to the show event.
 */
void Leaderboard::showEvent(QShowEvent *event) {
    QDialog::showEvent(event);
    refreshData();
}

/**
 * @brief Adjusts the column widths of a given table to fill the available space.
 *
 * @param table Pointer to the QTableView to adjust.
 */
void Leaderboard::adjustTableColumns(QTableView* table) {
    if (!table || !table->model()) return;

    int columnCount = table->model()->columnCount();
    if (columnCount == 0) return;

    QHeaderView* hHeader = table->horizontalHeader();
    hHeader->setSectionResizeMode(QHeaderView::Stretch);
    hHeader->setSectionsClickable(false);

    QHeaderView* vHeader = table->verticalHeader();
    vHeader->setSectionResizeMode(QHeaderView::Fixed);
    vHeader->setDefaultSectionSize(30);
}

/**
 * @brief Handles the resize event.
 *
 * Calls the base class implementation and adjusts the columns of both score and time tables accordingly.
 *
 * @param event Pointer to the resize event.
 */
void Leaderboard::resizeEvent(QResizeEvent *event) {
    QDialog::resizeEvent(event);

    adjustTableColumns(ui->tableScore);
    adjustTableColumns(ui->tableTime);
}

/**
 * @brief Deletes all stored score and time leaderboard data.
 *
 * Opens the database, performs the deletion, and refreshes the displayed data.
 */
void Leaderboard::deleteLeaderboard() {
    if (d->open()) {
        d->deleteScoreandTime();
        refreshData();
    }
}
