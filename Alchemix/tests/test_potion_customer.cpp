#undef NDEBUG
#include <cassert>
#include <cmath>
#include <iostream>
#include <type_traits>

#include "../src/models/Ingredient.h"
#include "../src/models/Potion.h"
#include "../src/models/PotionRequest.h"
#include "../src/models/Customer.h"
#include "../src/models/CustomerFactory.h"
#include "../src/models/Villager.h"
#include "../src/models/Witch.h"
#include "../src/exceptions/InvalidPotionException.h"

static_assert(std::is_abstract<Customer>::value,
              "Customer must be an abstract class.");

int main() {
    Ingredient chamomile(1, "Chamomile", 10,
                         "Calms nerves and helps treat insomnia and mild headaches.");
    Ingredient mintLeaf(3, "Mint Leaf", 10,
                        "Reduces high fever and gives refreshing energy.");
    Ingredient willowBark(4, "Willow Bark", 14,
                          "Natural painkiller that eases inflammation and body aches.");
    Ingredient nightshade(9, "Nightshade", 22,
                          "Toxic dark plant used in poisonous and malicious brews.");

    Potion potion;
    assert(!potion.isReady());

    potion.addIngredient(chamomile);
    potion.addIngredient(mintLeaf);

    bool duplicateCaught = false;
    try {
        potion.addIngredient(chamomile);
    } catch (const InvalidPotionException&) {
        duplicateCaught = true;
    }
    assert(duplicateCaught);

    potion.addIngredient(willowBark);
    assert(potion.isReady());
    assert(potion.calculateTotalCost() == 34);

    bool overflowCaught = false;
    try {
        potion.addIngredient(nightshade);
    } catch (const InvalidPotionException&) {
        overflowCaught = true;
    }
    assert(overflowCaught);

    Potion incompletePotion;

    bool incompleteCaught = false;
    try {
        incompletePotion.validateForBrewing();
    } catch (const InvalidPotionException&) {
        incompleteCaught = true;
    }
    assert(incompleteCaught);

    PotionRequest feverReq(
        101, "High Fever & Headache",
        "Cure fever and headache", false, 30
    );
    feverReq.addIngredientWeight(1, 10);
    feverReq.addIngredientWeight(3, 10);
    feverReq.addIngredientWeight(4, 10);

    assert(feverReq.calculatePotency(potion) == 30);
    assert(std::abs(feverReq.calculateAccuracy(potion) - 100.0) < 0.001);
    assert(potion.calculateBeneficialCost(feverReq) == 34);

    PotionRequest mixedReq(
        103, "Mixed Request", "Positive and negative weights", false, 30
    );
    mixedReq.addIngredientWeight(1, 12);
    mixedReq.addIngredientWeight(3, 8);
    mixedReq.addIngredientWeight(4, -5);

    assert(mixedReq.calculatePotency(potion) == 15);
    assert(std::abs(mixedReq.calculateAccuracy(potion) - 50.0) < 0.001);

    PotionRequest highReq(
        104, "High Potency", "Accuracy limit test", false, 30
    );
    highReq.addIngredientWeight(1, 20);
    highReq.addIngredientWeight(3, 20);
    highReq.addIngredientWeight(4, 20);

    assert(highReq.calculatePotency(potion) == 60);
    assert(std::abs(highReq.calculateAccuracy(potion) - 100.0) < 0.001);

    PotionRequest thresholdReq(
        105, "Threshold Test", "Exact satisfaction threshold", false, 30
    );
    thresholdReq.addIngredientWeight(1, 7);
    thresholdReq.addIngredientWeight(3, 7);
    thresholdReq.addIngredientWeight(4, 7);

    assert(thresholdReq.calculatePotency(potion) == 21);
    assert(std::abs(thresholdReq.calculateAccuracy(potion) - 70.0) < 0.001);

    PotionRequest zeroReq(
        106, "Zero Potency", "Zero weight test", false, 30
    );

    assert(zeroReq.calculatePotency(potion) == 0);
    assert(std::abs(zeroReq.calculateAccuracy(potion) - 0.0) < 0.001);

    PotionRequest negativeReq(
        107, "Negative Potency", "Negative weight test", false, 30
    );
    negativeReq.addIngredientWeight(1, -10);
    negativeReq.addIngredientWeight(3, -10);
    negativeReq.addIngredientWeight(4, -10);

    assert(negativeReq.calculatePotency(potion) == -30);
    assert(std::abs(negativeReq.calculateAccuracy(potion) - 0.0) < 0.001);

    PotionRequest noMinimumReq(
        108, "No Minimum", "Zero minimum test", false, 0
    );

    assert(std::abs(noMinimumReq.calculateAccuracy(potion) - 100.0) < 0.001);

    Customer* villager = new Villager("Elena", "Help my fever", feverReq);

    assert(villager->isSatisfiedBy(potion));
    assert(villager->calculateReward(potion) == 41);
    assert(villager->calculateReputationChange(potion) == 10);
    assert(villager->calculateRefusalReputationChange() == -15);

    PotionRequest darkReq(
        102, "Dark Hex", "Malicious curse", true, 30
    );
    darkReq.addIngredientWeight(1, 10);
    darkReq.addIngredientWeight(3, 10);
    darkReq.addIngredientWeight(4, 10);

    Customer* witch = new Witch("Morgana", "Brew a dark hex", darkReq);

    assert(witch->isSatisfiedBy(potion));
    assert(witch->calculateReward(potion) == 61);
    assert(witch->calculateReputationChange(potion) == -15);
    assert(witch->calculateRefusalReputationChange() == 15);

    Potion weakPotion;
    weakPotion.addIngredient(chamomile);

    assert(!villager->isSatisfiedBy(weakPotion));
    assert(villager->calculateReputationChange(weakPotion) == -10);

    assert(!witch->isSatisfiedBy(weakPotion));
    assert(witch->calculateReward(weakPotion) == 0);
    assert(witch->calculateReputationChange(weakPotion) == -5);

    PotionRequest normalWitchReq(
        109, "Healing Request", "A non-malicious request", false, 30
    );
    normalWitchReq.addIngredientWeight(1, 10);
    normalWitchReq.addIngredientWeight(3, 10);
    normalWitchReq.addIngredientWeight(4, 10);

    Witch normalWitch(
        "Selene", "I need a healing potion.", normalWitchReq
    );

    assert(normalWitch.isSatisfiedBy(potion));
    assert(normalWitch.calculateReputationChange(potion) == 8);
    assert(normalWitch.calculateReputationChange(weakPotion) == -15);

    Potion removalPotion;
    removalPotion.addIngredient(chamomile);
    removalPotion.addIngredient(mintLeaf);
    removalPotion.addIngredient(willowBark);

    assert(removalPotion.isReady());

    removalPotion.removeIngredient(1);

    assert(!removalPotion.isReady());
    assert(removalPotion.getIngredients().size() == 2);
    assert(removalPotion.calculateTotalCost() == 24);

    removalPotion.clear();

    assert(removalPotion.getIngredients().isEmpty());
    assert(!removalPotion.isReady());
    assert(removalPotion.calculateTotalCost() == 0);

    const QVector<PotionRequest> catalog = CustomerFactory::getRequestCatalog();
    assert(catalog.size() == 14);
    assert(catalog.first().getId() == 101);
    assert(catalog.last().getId() == 114);
    QRandomGenerator rng(2026);
    CustomerFactory factory;
    factory.reset(rng);
    const QVector<Customer*> firstDay = factory.createDailyCustomers(1, rng);
    assert(firstDay.size() == 2);
    int witches = 0;
    for (Customer* customer : firstDay) {
        if (dynamic_cast<Witch*>(customer)) {
            assert(customer->getRequest().getIsMalicious());
            ++witches;
        } else {
            assert(dynamic_cast<Villager*>(customer));
            assert(!customer->getRequest().getIsMalicious());
        }
        delete customer;
    }
    assert(witches == 1);

    delete villager;
    delete witch;

    std::cout << "All (Potion & Customer) unit tests passed successfully!"
              << std::endl;

    return 0;
}
