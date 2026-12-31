#include "GameOverDialog.h"
#include "ui_GameOverDialog.h"
#include "UiArt.h"

GameOverDialog::GameOverDialog(int day, int gold, int reputation, bool completed,
                               const QPixmap& art, QWidget *parent)
    : QDialog(parent), ui(new Ui::GameOverDialog)
{
    ui->setupUi(this);
    ui->resultArt->setPixmap(art.scaled(112, 112, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    ui->resultTitleLabel->setText(completed ? "Victory!" : "Game over");
    ui->resultMessageLabel->setText(completed
        ? "You completed the final day and protected your shop's reputation."
        : "Your shop's reputation has fallen below the minimum. The enchanted door must close... for now.");
    ui->resultDayLabel->setText(QString::number(day));
    UiArt::setGold(ui->resultGoldLabel, QString::number(gold));
    ui->resultReputationLabel->setText(QString("%1%").arg(reputation));
    connect(ui->restartButton, &QPushButton::clicked, this, &QDialog::accept);
    connect(ui->exitButton, &QPushButton::clicked, this, &QDialog::reject);
}

GameOverDialog::~GameOverDialog()
{
    delete ui;
}
