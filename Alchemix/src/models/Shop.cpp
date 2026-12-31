#include "Shop.h"
#include "../exceptions/OutOfStockException.h"

Shop::Shop() {
    catalog.append(Ingredient(1, "Chamomile", 10, "Calms nerves and helps treat insomnia and mild headaches."));
    catalog.append(Ingredient(2, "Ginger Root", 12, "Relieves nausea, stomach ache, and dizziness."));
    catalog.append(Ingredient(3, "Mint Leaf", 10, "Reduces high fever and gives refreshing energy."));
    catalog.append(Ingredient(4, "Willow Bark", 14, "Natural painkiller that eases inflammation and body aches."));
    catalog.append(Ingredient(5, "Honeycomb", 12, "Soothes sore throat, cough, and softens bitter mixtures."));
    catalog.append(Ingredient(6, "Moonflower", 18, "Restores deep vitality and cures severe exhaustion."));
    catalog.append(Ingredient(7, "Mandrake Root", 20, "Strong magical root used in both healing tonics and curses."));
    catalog.append(Ingredient(8, "Lavender", 15, "Induces deep sleep; useful for rest potions or sleeping hexes."));
    catalog.append(Ingredient(9, "Nightshade", 22, "Toxic dark plant used in poisonous and malicious brews."));
    catalog.append(Ingredient(10, "Shadow Moss", 25, "Dark cave moss used in blindness and shadow curses."));
    catalog.append(Ingredient(11, "Spider Venom", 28, "Potent venom used in paralysis and weakness potions."));
    catalog.append(Ingredient(12, "Phoenix Ash", 35, "Rare alchemical catalyst that boosts powerful recipes."));

    restock();
}

QVector<Ingredient> Shop::getCatalog() const {
    return catalog;
}

Ingredient Shop::getIngredientById(int ingredientId) const {
    for (int i = 0; i < catalog.size(); i++) {
        if (catalog[i].getId() == ingredientId) {
            return catalog[i];
        }
    }
    return Ingredient();
}

int Shop::getAvailableStock(int ingredientId) const {
    if (!dailyStock.contains(ingredientId)) {
        return 0;
    }
    return dailyStock.value(ingredientId);
}

int Shop::purchaseItem(int ingredientId, int quantity) {
    if (quantity <= 0) {
        return 0;
    }

    Ingredient item = getIngredientById(ingredientId);
    if (item.getId() == 0) {
        throw OutOfStockException("Unknown Ingredient (ID: " + QString::number(ingredientId) + ")");
    }

    if (getAvailableStock(ingredientId) < quantity) {
        throw OutOfStockException(item.getName());
    }

    dailyStock[ingredientId] = dailyStock[ingredientId] - quantity;
    return item.getCost() * quantity;
}

void Shop::restock() {
    dailyStock[1] = 8;  // Chamomile
    dailyStock[2] = 8;  // Ginger Root
    dailyStock[3] = 8;  // Mint Leaf
    dailyStock[4] = 6;  // Willow Bark
    dailyStock[5] = 6;  // Honeycomb
    dailyStock[6] = 5;  // Moonflower
    dailyStock[7] = 5;  // Mandrake Root
    dailyStock[8] = 6;  // Lavender
    dailyStock[9] = 4;  // Nightshade
    dailyStock[10] = 4; // Shadow Moss
    dailyStock[11] = 3; // Spider Venom
    dailyStock[12] = 2; // Phoenix Ash
}
