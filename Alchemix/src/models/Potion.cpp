#include "Potion.h"
#include "PotionRequest.h"
#include "../exceptions/InvalidPotionException.h"

Potion::Potion() {}

void Potion::addIngredient(const Ingredient& ing) {
    if (ing.getId() <= 0) {
        throw InvalidPotionException("Invalid ingredient selected.");
    }
    
    // Enforce the 3-ingredient limit and prevent duplicate ingredients.
    if (selectedIngredients.size() >= MAX_SLOTS) {
        throw InvalidPotionException("Cauldron is full! You can only add up to 3 ingredients.");
    }

    for (const Ingredient& existing : selectedIngredients) {
        if (existing.getId() == ing.getId()) {
            throw InvalidPotionException("Duplicate ingredients are not allowed in the same potion.");
        }
    }

    selectedIngredients.append(ing);
}

void Potion::removeIngredient(int slotIndex) {
    if (slotIndex < 0 || slotIndex >= selectedIngredients.size()) {
        return;
    }
    selectedIngredients.removeAt(slotIndex);
}

void Potion::clear() {
    selectedIngredients.clear();
}

bool Potion::isReady() const {
    return selectedIngredients.size() == MAX_SLOTS;
}

void Potion::validateForBrewing() const {
    if (!isReady()) {
        throw InvalidPotionException("Potion requires exactly 3 ingredients before mixing.");
    }
}

QVector<Ingredient> Potion::getIngredients() const {
    return selectedIngredients;
}

int Potion::calculateTotalCost() const {
    int total = 0;
    for (const Ingredient& ing : selectedIngredients) {
        total += ing.getCost();
    }
    return total;
}

int Potion::calculateBeneficialCost(const PotionRequest& req) const {
    int beneficialTotal = 0;
    for (const Ingredient& ing : selectedIngredients) {
        if (req.isBeneficial(ing.getId())) {
            beneficialTotal += ing.getCost();
        }
    }
    return beneficialTotal;
}
