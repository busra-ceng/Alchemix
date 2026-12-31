#ifndef GAMEOVERDIALOG_H
#define GAMEOVERDIALOG_H

#include <QDialog>
#include <QPixmap>

namespace Ui { class GameOverDialog; }
class GameOverDialog : public QDialog
{
    Q_OBJECT
public:
    explicit GameOverDialog(int day, int gold, int reputation, bool completed,
                            const QPixmap& art, QWidget *parent = nullptr);
    ~GameOverDialog();

private:
    Ui::GameOverDialog *ui;
};
#endif
