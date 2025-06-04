#ifndef LEADERBOARD_H
#define LEADERBOARD_H

#include <QDialog>
#include "database/database.h"
#include "qtableview.h"
#include <QShowEvent>

QT_BEGIN_NAMESPACE
namespace Ui {
class Leaderboard;
}
QT_END_NAMESPACE

class Leaderboard: public QDialog {
    Q_OBJECT

private:
    Ui::Leaderboard *ui;
    Database* d;
    void adjustTableColumns(QTableView* table);

protected:
    void resizeEvent(QResizeEvent *event) override;
    void showEvent(QShowEvent *event) override;  // Ajouté

public:
    Leaderboard(QWidget *parent = nullptr);
    ~Leaderboard();
    void refreshData();
    void deleteLeaderboard();
};

#endif // LEADERBOARD_H
