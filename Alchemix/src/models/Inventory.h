#ifndef INVENTORY_H
#define INVENTORY_H

#include <QMap>

class Inventory {
private:
    QMap<int, int> stock;

public:
    Inventory();

    void initializeStartingStock();
    bool hasStock(int ingredientId, int quantity) const;
    int getStockCount(int ingredientId) const;
    QMap<int, int> getAllStock() const;
    void addItem(int ingredientId, int quantity);
    void useItem(int ingredientId);
};

#endif
