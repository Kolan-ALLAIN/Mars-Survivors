#include "leaderboard.h"
#include "ui_leaderboard.h"

Leaderboard::Leaderboard(QWidget *parent): QDialog(parent), ui(new Ui::Leaderboard) {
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

    #btnDelete {
        border: 2px solid red;
        background-color: rgb(255, 0, 0); /* rouge */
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
    refreshData();  // Utilise la nouvelle méthode

    connect(ui->btnQuit, SIGNAL(clicked(bool)), parent, SLOT(goToPrevious()));
    connect(ui->btnDelete, &QPushButton::clicked, this, &Leaderboard::deleteLeaderboard);
}

Leaderboard::~Leaderboard() {
    delete ui;
    delete d;
}

/**
 * @brief Leaderboard::refreshData
 *
 * Rafraîchit les valeurs des deux tables et récupère les données enregistrées.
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
 * @brief Leaderboard::showEvent
 *
 * Méthode héritée de Qt Widgets.
 *
 *
 * @param event
 */
void Leaderboard::showEvent(QShowEvent *event) {
    QDialog::showEvent(event);
    refreshData();
}

/**
 * @brief Leaderboard::adjustTableColumns
 *
 * Ajuste la taille des colonnes d'une table donnée afin d'utiliser tout l'espace disponible.
 *
 * @param table La table à ajuster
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
 * @brief Leaderboard::resizeEvent
 *
 * Méthode héritée de Qt Widgets.
 * Redimensionne automatiquement les tables affichées.
 *
 * @param event
 */
void Leaderboard::resizeEvent(QResizeEvent *event) {
    QDialog::resizeEvent(event);

    adjustTableColumns(ui->tableScore);
    adjustTableColumns(ui->tableTime);
}

/**
 * @brief Leaderboard::deleteLeaderboard
 *
 * Supprime entièrement les classements du score et du temps enregistrés.
 */
void Leaderboard::deleteLeaderboard() {
    if (d->open()) {
        d->deleteScoreandTime();
        refreshData();
    }
}
