#include "leaderboard.h"
#include "ui_leaderboard.h"

Leaderboard::Leaderboard(QWidget *parent): QDialog(parent), ui(new Ui::Leaderboard) {
    ui->setupUi(this);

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

