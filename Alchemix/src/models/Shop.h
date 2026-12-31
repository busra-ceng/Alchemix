#ifndef SHOP_H
#define SHOP_H

#include <QVector>
#include <QMap>
#include "Ingredient.h"

class Shop {
private:
    QVector<Ingredient> catalog;
    QMap<int, int> dailyStock;

public:
    Shop();

    QVector<Ingredient> getCatalog() const;
    Ingredient getIngredientById(int ingredientId) const;
    int getAvailableStock(int ingredientId) const;
    int purchaseItem(int ingredientId, int quantity);
    void restock();
};

#endif
