#ifndef LEADERBOARD_H
#define LEADERBOARD_H

#include <QDialog>

QT_BEGIN_NAMESPACE
namespace Ui {
    class Leaderboard;
}
QT_END_NAMESPACE

class Leaderboard: public QDialog {
    Q_OBJECT

    private:
        Ui::Leaderboard *ui;

    public:
        Leaderboard(QWidget *parent = nullptr);
        ~Leaderboard();
};

#endif // LEADERBOARD_H
