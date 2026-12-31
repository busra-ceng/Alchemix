#ifndef RECIPEBOOKDIALOG_H
#define RECIPEBOOKDIALOG_H

#include <QDialog>
#include "../models/PotionBook.h"

namespace Ui { class RecipeBookDialog; }

class RecipeBookDialog : public QDialog
{
    Q_OBJECT
public:
    explicit RecipeBookDialog(const PotionBook& book, QWidget *parent = nullptr);
    ~RecipeBookDialog();

private:
    Ui::RecipeBookDialog *ui;
    const PotionBook& book;
    void showIngredient(int row);
    void showRequest(int row);
};

#endif
