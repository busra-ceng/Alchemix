#ifndef VILLAGER_H
#define VILLAGER_H

#include "Customer.h"

class Villager : public Customer {
private:
    double rewardMultiplier;

public:
    Villager(const QString& name, const QString& dlg, const PotionRequest& req, double multiplier = 1.2);

    int calculateReward(const Potion& potion) const override;
    int calculateReputationChange(const Potion& potion) const override;
    QString getReactionDialogue(bool satisfied) const override;
    int calculateRefusalReputationChange() const override;
};

#endif // VILLAGER_H
