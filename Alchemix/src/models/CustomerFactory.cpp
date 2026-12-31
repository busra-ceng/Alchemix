#include "CustomerFactory.h"
#include "Villager.h"
#include "Witch.h"
#include <QtGlobal>

namespace {
// Names are also portrait keys in resources/images/asset_map.json.
// Adding a name here does not require defining a new recipe.
const QVector<QString> villagerNames = {"Elena", "Arthur", "Clara", "Ethan", "Lucas", "Sophia", "Liam", "Hannah", "Noah", "Grace"};
const QVector<QString> witchNames = {"Morgana", "Vespera", "Lilith", "Selene"};

// Dialogue travels with the request, not with the character's name.
struct RequestTemplate {
    PotionRequest request;
    QString dialogue;
};

QVector<RequestTemplate> buildRequestCatalog() {
    QVector<RequestTemplate> entries;

    PotionRequest req1(101, "High Fever & Headache",
                       "A cooling and pain-relieving remedy for high fever and mild headaches.",
                       false, 25);
    req1.addIngredientWeight(1, 10);
    req1.addIngredientWeight(3, 12);
    req1.addIngredientWeight(4, 10);
    req1.addIngredientWeight(9, -10);
    entries.append(RequestTemplate{req1, "Good morning alchemist! My son woke up with a high fever and headache. Can you brew something to cool him down?"});

    PotionRequest req2(102, "Hex of Sleepless Shadows",
                       "A dark curse potion combining shadow magic and deep slumber.",
                       true, 30);
    req2.addIngredientWeight(8, 10);
    req2.addIngredientWeight(9, 12);
    req2.addIngredientWeight(10, 12);
    req2.addIngredientWeight(12, 8);
    req2.addIngredientWeight(1, -8);
    entries.append(RequestTemplate{req2, "I need a strong dark potion with shadow and deep sleep effects to curse my rival. Make it toxic and powerful, and I will pay you well."});

    PotionRequest req3(103, "Insomnia & Nervous Exhaustion",
                       "A calming draught to soothe nerves and induce deep sleep.",
                       false, 25);
    req3.addIngredientWeight(1, 12);
    req3.addIngredientWeight(8, 12);
    req3.addIngredientWeight(7, 8);
    req3.addIngredientWeight(3, -6);
    entries.append(RequestTemplate{req3, "I haven't slept properly in three nights. My nerves are frayed - please brew something to help me rest."});

    PotionRequest req4(104, "Nausea & Sore Throat",
                       "A soothing mixture to settle the stomach and ease throat irritation.",
                       false, 25);
    req4.addIngredientWeight(2, 12);
    req4.addIngredientWeight(5, 10);
    req4.addIngredientWeight(3, 8);
    req4.addIngredientWeight(11, -12);
    entries.append(RequestTemplate{req4, "I feel dizzy and nauseous, and my throat is terribly sore. Do you have a gentle remedy for me?"});

    PotionRequest req5(105, "Severe Exhaustion & Body Aches",
                       "A restorative tonic to restore vitality and ease inflammation.",
                       false, 28);
    req5.addIngredientWeight(6, 14);
    req5.addIngredientWeight(4, 10);
    req5.addIngredientWeight(7, 8);
    req5.addIngredientWeight(10, -10);
    entries.append(RequestTemplate{req5, "I have been feeling completely exhausted, and my muscles ache badly. I need something strong to recover."});

    PotionRequest req6(106, "Curse of Blindness & Weakness",
                       "A malicious venom and shadow brew designed to weaken a foe.",
                       true, 32);
    req6.addIngredientWeight(9, 10);
    req6.addIngredientWeight(10, 12);
    req6.addIngredientWeight(11, 12);
    req6.addIngredientWeight(12, 8);
    entries.append(RequestTemplate{req6, "The town council crossed me again. Brew me a bitter curse of weakness and shadow - and keep quiet about it."});

    PotionRequest req7(107, "Stomach Ache & Dizziness",
                       "A soothing remedy to stop nausea, stomach pain, and dizziness.",
                       false, 25);
    req7.addIngredientWeight(2, 14);
    req7.addIngredientWeight(1, 10);
    req7.addIngredientWeight(5, 8);
    req7.addIngredientWeight(9, -10);
    entries.append(RequestTemplate{req7, "My stomach hurts badly and the whole room feels like it is spinning. Can you make something to calm my nausea?"});

    PotionRequest req8(108, "Bad Cough & Throat Pain",
                       "A gentle mixture to soothe a sore throat and stop coughing.",
                       false, 25);
    req8.addIngredientWeight(5, 14);
    req8.addIngredientWeight(3, 10);
    req8.addIngredientWeight(4, 8);
    req8.addIngredientWeight(11, -12);
    entries.append(RequestTemplate{req8, "I have been coughing all morning and my throat burns when I speak. Please brew something soothing for me."});

    PotionRequest req9(109, "Swollen Joints & Body Pain",
                       "A strong healing tonic to reduce inflammation and body aches.",
                       false, 28);
    req9.addIngredientWeight(4, 14);
    req9.addIngredientWeight(7, 10);
    req9.addIngredientWeight(6, 8);
    req9.addIngredientWeight(10, -10);
    entries.append(RequestTemplate{req9, "My knees are swollen and my whole body aches after working in the rain. I need a strong painkiller."});

    PotionRequest req10(110, "Hex of Paralysis & Poison",
                        "A dangerous venom and toxin brew meant to weaken an enemy.",
                        true, 32);
    req10.addIngredientWeight(11, 14);
    req10.addIngredientWeight(9, 12);
    req10.addIngredientWeight(12, 10);
    req10.addIngredientWeight(5, -8);
    entries.append(RequestTemplate{req10, "I need a powerful poison with spider venom to make my rival weak and unable to move. Make it strong and I will pay well."});

    PotionRequest req11(111, "Stress & Sleepless Nights",
                        "A calming sleep tonic to relax nerves and bring deep rest.",
                        false, 25);
    req11.addIngredientWeight(1, 12);
    req11.addIngredientWeight(8, 12);
    req11.addIngredientWeight(6, 8);
    req11.addIngredientWeight(11, -10);
    entries.append(RequestTemplate{req11, "I am too stressed to fall asleep at night. Can you brew a gentle potion to calm my nerves and help me sleep?"});

    PotionRequest req12(112, "High Fever & Deep Weakness",
                        "A cooling and restorative potion to cure fever and exhaustion.",
                        false, 28);
    req12.addIngredientWeight(3, 12);
    req12.addIngredientWeight(6, 12);
    req12.addIngredientWeight(2, 8);
    req12.addIngredientWeight(9, -12);
    entries.append(RequestTemplate{req12, "A high fever left me completely weak and drained of energy. I need something cooling to bring my strength back."});

    PotionRequest req13(113, "Stomach Upset & Throat Irritation",
                        "A mild healing brew for stomach upset and throat irritation.",
                        false, 26);
    req13.addIngredientWeight(2, 12);
    req13.addIngredientWeight(5, 12);
    req13.addIngredientWeight(7, 8);
    req13.addIngredientWeight(10, -10);
    entries.append(RequestTemplate{req13, "I feel sick to my stomach and my throat is sore too. Could you mix a sweet, gentle remedy for me?"});

    PotionRequest req14(114, "Curse of Dark Shadows",
                        "A potent dark curse boosted by rare alchemical ash.",
                        true, 34);
    req14.addIngredientWeight(12, 14);
    req14.addIngredientWeight(10, 12);
    req14.addIngredientWeight(7, 10);
    req14.addIngredientWeight(1, -8);
    entries.append(RequestTemplate{req14, "Brew me a rare dark curse with shadow magic and a powerful catalyst. Keep quiet about our deal, and you will earn good gold."});

    return entries;
}

const QVector<RequestTemplate>& requestCatalog() {
    static const QVector<RequestTemplate> catalog = buildRequestCatalog();
    return catalog;
}

// Fisher-Yates shuffle, using the GameManager's seeded generator.
template <typename T>
void shufflePool(QVector<T>& pool, QRandomGenerator& random) {
    for (int i = pool.size() - 1; i > 0; --i)
        pool.swapItemsAt(i, random.bounded(i + 1));
}

} // namespace

QVector<PotionRequest> CustomerFactory::getRequestCatalog() {
    QVector<PotionRequest> result;
    for (const RequestTemplate& entry : requestCatalog())
        result.append(entry.request);
    return result;
}

int CustomerFactory::quotaForDay(int day) {
    return CampaignRules::quotaForDay(day);
}

int CustomerFactory::witchQuotaForDay(int day) {
    return CampaignRules::witchQuotaForDay(day);
}

void CustomerFactory::reset(QRandomGenerator& random) {
    shuffledVillagers = villagerNames;
    shuffledWitches = witchNames;
    healingOrder.clear();
    curseOrder.clear();
    const auto& catalog = requestCatalog();
    for (int i = 0; i < catalog.size(); ++i) {
        if (catalog[i].request.getIsMalicious()) curseOrder.append(i);
        else healingOrder.append(i);
    }

    // The existing catalog has ten villagers/ten healing requests
    // and four witches/four malicious requests.
    Q_ASSERT(shuffledVillagers.size() == healingOrder.size());
    Q_ASSERT(shuffledWitches.size() == curseOrder.size());
    shufflePool(shuffledVillagers, random);
    shufflePool(shuffledWitches, random);
    shufflePool(healingOrder, random);
    shufflePool(curseOrder, random);
}

QVector<Customer*> CustomerFactory::createDailyCustomers(int day, QRandomGenerator& random) const {
    const int quota = quotaForDay(day);
    if (quota == 0) return {};
    Q_ASSERT(!shuffledVillagers.isEmpty() && !shuffledWitches.isEmpty());

    const int witchCount = witchQuotaForDay(day);
    const int villagerOffset = CampaignRules::poolOffset(day, false);
    const int witchOffset = CampaignRules::poolOffset(day, true);

    const auto& catalog = requestCatalog();
    QVector<Customer*> dailyCustomers;
    dailyCustomers.reserve(quota);
    for (int i = 0; i < quota - witchCount; ++i) {
        const int position = villagerOffset + i;
        const QString& name = shuffledVillagers[CampaignRules::namePosition(position, shuffledVillagers.size())];
        const RequestTemplate& entry = catalog[healingOrder[CampaignRules::requestPosition(position, healingOrder.size())]];
        dailyCustomers.append(new Villager(name, entry.dialogue, entry.request));
    }
    for (int i = 0; i < witchCount; ++i) {
        const int position = witchOffset + i;
        const QString& name = shuffledWitches[CampaignRules::namePosition(position, shuffledWitches.size())];
        const RequestTemplate& entry = catalog[curseOrder[CampaignRules::requestPosition(position, curseOrder.size())]];
        dailyCustomers.append(new Witch(name, entry.dialogue, entry.request));
    }

    // Arrival order is independent of the customer type.
    shufflePool(dailyCustomers, random);
    return dailyCustomers;
}
