
#include "Villager.h"
#include <cmath>

Villager::Villager(const QString& name,
                   const QString& dialogue,
                   const PotionRequest& request,
                   double multiplier)
    : Customer(name, dialogue, request),
      rewardMultiplier(multiplier) {}

int Villager::calculateReward(const Potion& potion) const {
    int beneficialCost = potion.calculateBeneficialCost(request);

    return static_cast<int>(
        std::round(beneficialCost * rewardMultiplier)
    );
}

// +10 reputation if satisfied, -10 if failed.
int Villager::calculateReputationChange(const Potion& potion) const {
    return isSatisfiedBy(potion) ? 10 : -10;
}

QString Villager::getReactionDialogue(bool satisfied) const {
    if (satisfied) {
        return "Thank you so much! I feel much better already.";
    }

    return "Oh no... This potion doesn't seem to help me.";
}

// Refusing a villager reduces reputation by 15
int Villager::calculateRefusalReputationChange() const { 
    return -15;
}

