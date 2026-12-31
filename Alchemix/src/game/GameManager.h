#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include <QVector>
#include <QRandomGenerator>
#include "../models/Customer.h"
#include "../models/CustomerFactory.h"
#include "../models/Inventory.h"
#include "../models/Potion.h"
#include "../models/PotionBook.h"
#include "../models/Shop.h"

class GameManager {
public:
    enum class Mode { Normal, Demo };

private:
    Mode mode = Mode::Normal;
    CustomerFactory customerFactory;
    int gold;
    int reputation;
    int minReputationLimit;
    int currentDay;
    int customersServedToday;
    int dailyCustomerQuota;
    Customer* currentCustomer;      // nullptr after being served or refused
    Potion activePotion;
    Inventory inventory;
    Shop shop;
    PotionBook potionBook;
    QVector<Customer*> customers;   // customers still waiting
    QRandomGenerator random;

    void prepareDailyCustomers();
    void requireActiveCustomer() const;
    void finishCustomer(int reputationChange);

public:
    explicit GameManager(quint32 seed = QRandomGenerator::global()->generate());
    ~GameManager();
    GameManager(const GameManager&) = delete;
    GameManager& operator=(const GameManager&) = delete;

    void startNewGame(Mode newMode = Mode::Normal);
    void selectIngredientForSlot(int ingId);
    void removeIngredientFromSlot(int slotIndex);
    void brewAndServePotion();
    void refuseCurrentCustomer();
    void nextCustomer();
    void endWorkDay();
    void startNextDay();
    void purchaseIngredient(int id, int qty);
    bool checkGameOver() const;
    bool hasWon() const;
    bool hasLost() const;
    Mode getMode() const;
    int getDayLimit() const;
    bool isFinalDay() const;

    int getGold() const;
    int getReputation() const;
    int getCurrentDay() const;
    int getCustomersServedToday() const;
    int getDailyCustomerQuota() const;
    Customer* getCurrentCustomer() const;

    // Read access for the GUI classes
    bool isDayOver() const;
    const Potion& getActivePotion() const;
    const Inventory& getInventory() const;
    const Shop& getShop() const;
    PotionBook* getPotionBook();
};

#endif // GAMEMANAGER_H
