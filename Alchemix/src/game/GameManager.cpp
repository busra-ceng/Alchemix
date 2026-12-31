#include "GameManager.h"
#include "CustomerFactory.h"
#include "CampaignRules.h"
#include <QtAlgorithms>
#include "../exceptions/GameException.h"
#include "../exceptions/InsufficientGoldException.h"
#include "../exceptions/OutOfStockException.h"

GameManager::GameManager(quint32 seed) : currentCustomer(nullptr), random(seed) {
    startNewGame();
}

GameManager::~GameManager() {
    delete currentCustomer;
    qDeleteAll(customers);
}

void GameManager::startNewGame(Mode newMode) {
    delete currentCustomer;
    qDeleteAll(customers);
    currentCustomer = nullptr;
    customers.clear();

    mode = newMode;
    customerFactory.reset(random);
    gold = 0;
    reputation = 100;
    minReputationLimit = 50;
    currentDay = 1;
    customersServedToday = 0;
    prepareDailyCustomers();

    activePotion.clear();
    inventory.initializeStartingStock();
    shop.restock();
}

void GameManager::selectIngredientForSlot(int ingId) {
    requireActiveCustomer();

    const Ingredient ingredient = shop.getIngredientById(ingId);
    if (ingredient.getId() != 0 && !inventory.hasStock(ingId, 1)) {
        throw OutOfStockException(ingredient.getName());
    }

    activePotion.addIngredient(ingredient);   // rejects invalid selections
    inventory.useItem(ingId);
}

void GameManager::removeIngredientFromSlot(int slotIndex) {
    const QVector<Ingredient> inCauldron = activePotion.getIngredients();
    if (slotIndex < 0 || slotIndex >= inCauldron.size()) {
        return;
    }
    inventory.addItem(inCauldron[slotIndex].getId(), 1);
    activePotion.removeIngredient(slotIndex);
}

void GameManager::brewAndServePotion() {
    requireActiveCustomer();
    activePotion.validateForBrewing();

    gold += currentCustomer->calculateReward(activePotion);
    finishCustomer(currentCustomer->calculateReputationChange(activePotion));
}

void GameManager::refuseCurrentCustomer() {
    requireActiveCustomer();

    // Ingredients left in the cauldron go back to the inventory.
    const QVector<Ingredient> inCauldron = activePotion.getIngredients();
    for (const Ingredient& ingredient : inCauldron) {
        inventory.addItem(ingredient.getId(), 1);
    }

    finishCustomer(currentCustomer->calculateRefusalReputationChange());
}

void GameManager::nextCustomer() {
    if (currentCustomer != nullptr || checkGameOver()) {
        return;
    }

    if (isDayOver()) {
        endWorkDay();
    } else {
        currentCustomer = customers.takeFirst();
    }
}

void GameManager::endWorkDay() {
    if (!isDayOver()) {
        throw GameException("The day is not over yet.");
    }
    activePotion.clear();
}

void GameManager::startNextDay() {
    if (!isDayOver() || checkGameOver()) {
        return;
    }

    currentDay++;
    customersServedToday = 0;
    prepareDailyCustomers();
    shop.restock();
}

void GameManager::purchaseIngredient(int id, int qty) {
    if (!isDayOver() || checkGameOver()) {
        throw GameException("The shop is only open at the end of the day.");
    }
    if (qty <= 0) {
        return;
    }

    // Check the gold first, because purchaseItem() reduces the shop stock.
    const int cost = shop.getIngredientById(id).getCost() * qty;
    if (shop.getAvailableStock(id) >= qty && cost > gold) {
        throw InsufficientGoldException(cost, gold);
    }

    gold -= shop.purchaseItem(id, qty);   // throws OutOfStockException
    inventory.addItem(id, qty);
}

bool GameManager::checkGameOver() const {
    return hasLost() || hasWon();
}

bool GameManager::hasLost() const {
    return CampaignRules::hasLost(reputation, minReputationLimit);
}

bool GameManager::hasWon() const {
    return CampaignRules::hasWon(reputation, minReputationLimit, currentDay, getDayLimit(), isDayOver());
}

GameManager::Mode GameManager::getMode() const { return mode; }
int GameManager::getDayLimit() const { return mode == Mode::Demo ? CampaignRules::demoDays() : CampaignRules::normalDays(); }
bool GameManager::isFinalDay() const { return currentDay == getDayLimit(); }

int GameManager::getGold() const { return gold; }
int GameManager::getReputation() const { return reputation; }
int GameManager::getCurrentDay() const { return currentDay; }
int GameManager::getCustomersServedToday() const { return customersServedToday; }
int GameManager::getDailyCustomerQuota() const { return dailyCustomerQuota; }
Customer* GameManager::getCurrentCustomer() const { return currentCustomer; }
bool GameManager::isDayOver() const { return customersServedToday >= dailyCustomerQuota; }
const Potion& GameManager::getActivePotion() const { return activePotion; }
const Inventory& GameManager::getInventory() const { return inventory; }
const Shop& GameManager::getShop() const { return shop; }
PotionBook* GameManager::getPotionBook() { return &potionBook; }

void GameManager::prepareDailyCustomers() {
    dailyCustomerQuota = CustomerFactory::quotaForDay(currentDay);
    customers = customerFactory.createDailyCustomers(currentDay, random);
    currentCustomer = customers.takeFirst();
}

void GameManager::requireActiveCustomer() const {
    if (currentCustomer == nullptr || checkGameOver()) {
        throw GameException("There is no customer waiting right now.");
    }
}

void GameManager::finishCustomer(int reputationChange) {
    reputation = qBound(0, reputation + reputationChange, 100);
    customersServedToday++;
    activePotion.clear();
    delete currentCustomer;
    currentCustomer = nullptr;
}

 
        
   
