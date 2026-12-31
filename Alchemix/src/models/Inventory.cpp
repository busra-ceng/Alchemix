#include "Inventory.h"
#include "../exceptions/OutOfStockException.h"
#include <QString>

Inventory::Inventory() {
    initializeStartingStock();
}

void Inventory::initializeStartingStock() {
    stock.clear();

    stock[1] = 5;  // Chamomile
    stock[2] = 5;  // Ginger Root
    stock[3] = 5;  // Mint Leaf
    stock[4] = 4;  // Willow Bark
    stock[5] = 4;  // Honeycomb

    stock[6] = 3;  // Moonflower
    stock[7] = 3;  // Mandrake Root
    stock[8] = 3;  // Lavender

    stock[9] = 2;  // Nightshade
    stock[10] = 2; // Shadow Moss
    stock[11] = 2; // Spider Venom
    stock[12] = 1; // Phoenix Ash
}

bool Inventory::hasStock(int ingredientId, int quantity) const {
    if (quantity <= 0) {
        return false;
    }
    if (!stock.contains(ingredientId)) {
        return false;
    }
    return stock.value(ingredientId) >= quantity;
}

int Inventory::getStockCount(int ingredientId) const {
    if (!stock.contains(ingredientId)) {
        return 0;
    }
    return stock.value(ingredientId);
}

QMap<int, int> Inventory::getAllStock() const {
    return stock;
}

void Inventory::addItem(int ingredientId, int quantity) {
    if (quantity <= 0) {
        return;
    }
    int currentCount = getStockCount(ingredientId);
    stock[ingredientId] = currentCount + quantity;
}

void Inventory::useItem(int ingredientId) {
    if (!hasStock(ingredientId, 1)) {
        throw OutOfStockException("Ingredient ID: " + QString::number(ingredientId));
    }
    stock[ingredientId] = stock[ingredientId] - 1;
}
