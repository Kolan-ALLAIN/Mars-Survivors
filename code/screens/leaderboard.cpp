#include "leaderboard.h"
#include "ui_leaderboard.h"

Leaderboard::Leaderboard(QWidget *parent): QDialog(parent), ui(new Ui::Leaderboard) {
    ui->setupUi(this);

    QString buttonStyle = R"(
    QPushButton {
        border: 2px solid orange;
        background-color: rgba(255, 255, 255, 0.75);
        color: white;
        padding: 6px 12px;
        font-size: 14px;
    }

    QPushButton:hover {
        background-color: rgba(255, 165, 0, 30);  /* orange clair */
    }

    QPushButton:pressed {
        background-color: rgba(255, 165, 0, 80);  /* orange un peu plus vif */
    }
    )";

    QList<QPushButton*> buttons = this->findChildren<QPushButton*>();
    for (QPushButton* button : buttons) {
        button->setStyleSheet(buttonStyle);
    }
    d = new Database();
    if (d->open())
    {
        QSqlQueryModel *ModelScore = d->getQueryModelScore();
        QSqlQueryModel *ModelTime = d->getQueryModelTime();

        ui->tableScore->setModel(ModelScore);
        ui->tableTime->setModel(ModelTime);

        // Appel immédiat pour ajuster une première fois
        adjustTableColumns(ui->tableScore);
        adjustTableColumns(ui->tableTime);

    }


    connect(ui->btnQuit, SIGNAL(clicked(bool)), parent, SLOT(goToPrevious()));
}

Leaderboard::~Leaderboard() {
    delete ui;
}


void Leaderboard::adjustTableColumns(QTableView* table)
{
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








void Leaderboard::resizeEvent(QResizeEvent *event)
{
    QDialog::resizeEvent(event);

    adjustTableColumns(ui->tableScore);
    adjustTableColumns(ui->tableTime);
}

