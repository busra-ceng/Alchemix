#ifndef POTION_H
#define POTION_H

#include <QVector>
#include "Ingredient.h"

class PotionRequest;

class Potion {
private:
    static constexpr int MAX_SLOTS = 3;
    QVector<Ingredient> selectedIngredients;

public:
    Potion();

    void addIngredient(const Ingredient& ing);
    void removeIngredient(int slotIndex);
    void clear();

    bool isReady() const;
    void validateForBrewing() const;

    QVector<Ingredient> getIngredients() const;
    int calculateTotalCost() const;
    int calculateBeneficialCost(const PotionRequest& req) const;
};

#endif // POTION_H
