#include "PotionRequest.h"
#include "Potion.h"
#include "Ingredient.h"

PotionRequest::PotionRequest()
    : id(0), title(""), description(""), isMalicious(false), minRequiredPotency(0) {}

PotionRequest::PotionRequest(int id, const QString& title, const QString& desc, bool malicious, int minPot)
    : id(id), title(title), description(desc), isMalicious(malicious), minRequiredPotency(minPot) {}

int PotionRequest::getId() const {
    return id;
}

QString PotionRequest::getTitle() const {
    return title;
}

QString PotionRequest::getDescription() const {
    return description;
}

bool PotionRequest::getIsMalicious() const {
    return isMalicious;
}

int PotionRequest::getMinRequiredPotency() const {
    return minRequiredPotency;
}

void PotionRequest::addIngredientWeight(int ingId, int weight) {
    ingredientWeights[ingId] = weight;
}

int PotionRequest::getWeightFor(int ingId) const {
    return ingredientWeights.value(ingId, 0);
}

bool PotionRequest::isBeneficial(int ingId) const {
    return ingredientWeights.value(ingId, 0) > 0;
}

QMap<int, int> PotionRequest::getEffectiveIngredients() const {
    QMap<int, int> effective;
    for (auto it = ingredientWeights.constBegin(); it != ingredientWeights.constEnd(); ++it) {
        if (it.value() > 0) {
            effective.insert(it.key(), it.value());
        }
    }
    return effective;
}

int PotionRequest::calculatePotency(const Potion& potion) const {
    int totalPotency = 0;
    const QVector<Ingredient> ingredients = potion.getIngredients();
    for (const Ingredient& ing : ingredients) {
        totalPotency += getWeightFor(ing.getId());
    }
    return totalPotency;
}

double PotionRequest::calculateAccuracy(const Potion& potion) const {
    if (minRequiredPotency <= 0) {
        return 100.0;
    }

    int potency = calculatePotency(potion);
    if (potency <= 0) {
        return 0.0;
    }
    
    // Clamp accuracy to a maximum of 100%.
    double accuracy = (static_cast<double>(potency) / static_cast<double>(minRequiredPotency)) * 100.0;
    if (accuracy > 100.0) {
        accuracy = 100.0;
    }
    return accuracy;
}
