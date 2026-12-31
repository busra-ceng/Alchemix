#ifndef SHOPDIALOG_H
#define SHOPDIALOG_H

#include <QDialog>
#include <QHash>
#include <QPixmap>
#include "GameManager.h"

class QPushButton;
class QLabel;
class QButtonGroup;
namespace Ui { class ShopDialog; }

class ShopDialog : public QDialog
{
    Q_OBJECT
public:
    explicit ShopDialog(GameManager& game, const QHash<int,QPixmap>& sprites,
                        QWidget *parent = nullptr);
    ~ShopDialog();

private slots:
    void buyIngredient();
    void updateCost();

private:
    Ui::ShopDialog *ui;
    GameManager& game;
    QButtonGroup* group = nullptr;
    QHash<int, QPushButton*> cards;
    QHash<int, QLabel*> storeStock;
    QHash<int, QLabel*> ownStock;
    int selectedIngredientId = 0;

    void createCards(const QHash<int,QPixmap>& sprites);
    void refreshShop();
};

#endif
