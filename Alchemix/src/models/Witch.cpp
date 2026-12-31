
#include "Witch.h"
#include <cmath>

Witch::Witch(const QString& name, const QString& dlg, const PotionRequest& req,
             double darkMultiplier, int penalty)
    : Customer(name, dlg, req), darkRewardMultiplier(darkMultiplier), cursePenalty(penalty) {}

int Witch::calculateReward(const Potion& potion) const {
    if (!isSatisfiedBy(potion)) {
        return 0; // No reward is given if the potion does not satisfy the witch.
    }

    int baseCost = potion.calculateBeneficialCost(request);

    if (baseCost <= 0) {
        baseCost = potion.calculateTotalCost();
    }

    return static_cast<int>(std::round(baseCost * darkRewardMultiplier));
}

int Witch::calculateReputationChange(const Potion& potion) const {
    bool satisfied = isSatisfiedBy(potion);

    if (request.getIsMalicious()) {
        if (satisfied) {
            return -15; // Reputation decreases when a malicious request is fulfilled.
        }

        return -cursePenalty; // A smaller reputation penalty is applied if the potion fails.
    }

    if (satisfied) {
        return 8; // Reputation increases when a non-malicious request is fulfilled.
    }

    return -(10 + cursePenalty); // Additional reputation is lost if a non-malicious request fails.
}

QString Witch::getReactionDialogue(bool satisfied) const {
    if (satisfied) {
        return "Deliciously potent... Here is your gold. Keep our little arrangement between us.";
    }

    return "Pathetic! You call yourself an alchemist? May a minor hex sour your cauldron!";
}

int Witch::calculateRefusalReputationChange() const {
    return 15; // Reputation increases when the witch's malicious request is refused.
}

