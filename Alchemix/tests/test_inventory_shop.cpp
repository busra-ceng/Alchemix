#include <iostream>
#include "../src/models/Ingredient.h"
#include "../src/models/Inventory.h"
#include "../src/models/Shop.h"
#include "../src/exceptions/GameException.h"
#include "../src/exceptions/InvalidPotionException.h"
#include "../src/exceptions/OutOfStockException.h"
#include "../src/exceptions/InsufficientGoldException.h"

int main() {
    int passedTests = 0;
    int totalTests = 0;

    std::cout << "=== Alchemix - Ingredient, Inventory, Shop & Exception Tests ===" << std::endl;

    // 1. Ingredient Test
    totalTests++;
    Ingredient sample(1, "Chamomile", 10, "Calms nerves.");
    if (sample.getId() == 1 && sample.getName() == "Chamomile" && sample.getCost() == 10) {
        std::cout << "[PASS] Test 1: Ingredient getters work correctly." << std::endl;
        passedTests++;
    } else {
        std::cout << "[FAIL] Test 1: Ingredient getters failed." << std::endl;
    }

    // 2. Inventory Starting Stock, Add, and Use Test
    totalTests++;
    Inventory inventory;
    bool initialOk = (inventory.getAllStock().size() == 12 && inventory.getStockCount(1) == 5);
    inventory.addItem(1, 3); // 5 + 3 = 8
    bool addOk = (inventory.getStockCount(1) == 8);
    inventory.useItem(1);    // 8 - 1 = 7
    bool useOk = (inventory.getStockCount(1) == 7 && inventory.hasStock(1, 7));

    if (initialOk && addOk && useOk) {
        std::cout << "[PASS] Test 2: Inventory initial stock, addItem, and useItem work correctly." << std::endl;
        passedTests++;
    } else {
        std::cout << "[FAIL] Test 2: Inventory basic stock operations failed." << std::endl;
    }

    // 3. Inventory OutOfStockException Test
    totalTests++;
    bool inventoryExceptionCaught = false;
    try {
        // Phoenix Ash (ID 12) starts with stock = 1
        inventory.useItem(12); // Now 0
        inventory.useItem(12); // Should throw OutOfStockException
    } catch (const OutOfStockException& e) {
        inventoryExceptionCaught = true;
        std::cout << "[PASS] Test 3: Inventory threw OutOfStockException -> "
                  << e.getMessage().toStdString() << std::endl;
        passedTests++;
    }
    if (!inventoryExceptionCaught) {
        std::cout << "[FAIL] Test 3: Inventory did not throw OutOfStockException." << std::endl;
    }

    // 4. Shop Catalog, Purchase, and Restock Test
    totalTests++;
    Shop shop;
    bool catalogOk = (shop.getCatalog().size() == 12 &&
                      shop.getIngredientById(12).getName() == "Phoenix Ash");
    int totalCost = shop.purchaseItem(1, 2); // 2 * 10 = 20 gold, dailyStock: 8 -> 6
    bool purchaseOk = (totalCost == 20 && shop.getAvailableStock(1) == 6);
    shop.restock();
    bool restockOk = (shop.getAvailableStock(1) == 8 && shop.getAvailableStock(12) == 2);

    if (catalogOk && purchaseOk && restockOk) {
        std::cout << "[PASS] Test 4: Shop catalog, purchaseItem, and restock work correctly." << std::endl;
        passedTests++;
    } else {
        std::cout << "[FAIL] Test 4: Shop operations failed." << std::endl;
    }

    // 5. Shop OutOfStockException Test
    totalTests++;
    bool shopExceptionCaught = false;
    try {
        // Phoenix Ash (ID 12) has dailyStock = 2, trying to buy 5
        shop.purchaseItem(12, 5);
    } catch (const OutOfStockException& e) {
        shopExceptionCaught = true;
        std::cout << "[PASS] Test 5: Shop threw OutOfStockException -> "
                  << e.getMessage().toStdString() << std::endl;
        passedTests++;
    }
    if (!shopExceptionCaught) {
        std::cout << "[FAIL] Test 5: Shop did not throw OutOfStockException." << std::endl;
    }

    // 6. Polymorphic Catch Test for InvalidPotionException and InsufficientGoldException
    totalTests++;
    bool invalidPotionCaught = false;
    bool insufficientGoldCaught = false;

    try {
        throw InvalidPotionException("Exactly 3 ingredients must be selected.");
    } catch (const GameException& e) {
        invalidPotionCaught = true;
    }

    try {
        throw InsufficientGoldException(50, 20);
    } catch (const GameException& e) {
        insufficientGoldCaught = true;
    }

    if (invalidPotionCaught && insufficientGoldCaught) {
        std::cout << "[PASS] Test 6: All custom exceptions caught polymorphically via GameException." << std::endl;
        passedTests++;
    } else {
        std::cout << "[FAIL] Test 6: Exception hierarchy polymorphic catch failed." << std::endl;
    }

    std::cout << "----------------------------------------------------------------" << std::endl;
    std::cout << "Result: " << passedTests << " / " << totalTests << " tests passed." << std::endl;

    return (passedTests == totalTests) ? 0 : 1;
}
