#ifndef WITCH_H
#define WITCH_H

#include "Customer.h"

class Witch : public Customer {
private:
    double darkRewardMultiplier;
    int cursePenalty;

public:
    Witch(const QString& name, const QString& dlg, const PotionRequest& req,
          double darkMultiplier = 1.8, int penalty = 5);

    int calculateReward(const Potion& potion) const override;
    int calculateReputationChange(const Potion& potion) const override;
    QString getReactionDialogue(bool satisfied) const override;
    int calculateRefusalReputationChange() const override;
};

#endif // WITCH_H
