#ifndef CUSTOMERFACTORY_H
#define CUSTOMERFACTORY_H

#include <QRandomGenerator>
#include <QVector>
#include <QString>
#include "Customer.h"
#include "../game/CampaignRules.h"

// One factory belongs to one playthrough. Fresh shuffled pools are created
// at restart; the day offsets preserve uniqueness across the campaign.
class CustomerFactory {
public:
    static QVector<PotionRequest> getRequestCatalog();
    static constexpr int campaignDays() { return CampaignRules::normalDays(); }
    static int quotaForDay(int day);
    static int witchQuotaForDay(int day);

    void reset(QRandomGenerator& random);
    // Ownership of each returned customer is transferred to GameManager.
    QVector<Customer*> createDailyCustomers(int day, QRandomGenerator& random) const;

private:
    QVector<QString> shuffledVillagers;
    QVector<QString> shuffledWitches;
    QVector<int> healingOrder;
    QVector<int> curseOrder;
};

#endif
