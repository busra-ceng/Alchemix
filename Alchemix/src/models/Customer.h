#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <QString>
#include <QVector>
#include "PotionRequest.h"
#include "Potion.h"

class Customer {
protected:
    QString name;
    QString dialogue;
    PotionRequest request;

public:
    Customer(const QString& name, const QString& dlg, const PotionRequest& req);
    virtual ~Customer();

    QString getName() const;
    QString getDialogue() const;
    PotionRequest getRequest() const;

    double evaluateAccuracy(const Potion& potion) const;
    bool isSatisfiedBy(const Potion& potion) const;

    virtual int calculateReward(const Potion& potion) const = 0;
    virtual int calculateReputationChange(const Potion& potion) const = 0;
    virtual QString getReactionDialogue(bool satisfied) const = 0;
    virtual int calculateRefusalReputationChange() const = 0;

};

#endif // CUSTOMER_H
