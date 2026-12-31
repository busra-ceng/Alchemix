#undef NDEBUG
#include <cassert>
#include <iostream>
#include <QSet>
#include <QStringList>
#include "../src/game/GameManager.h"
#include "../src/models/CustomerFactory.h"
#include "../src/models/Witch.h"
#include "../src/exceptions/GameException.h"

template<class F> bool throwsGame(F f) {
    try { f(); } catch (const GameException&) { return true; }
    return false;
}

static QStringList inspectDay(CustomerFactory& factory, int day, QRandomGenerator& rng,
                              QSet<QString>& allPairs) {
    QVector<Customer*> queue = factory.createDailyCustomers(day, rng);
    assert(queue.size() == CustomerFactory::quotaForDay(day));
    QSet<QString> names;
    QSet<int> requests;
    QStringList sequence;
    int witches = 0;
    for (Customer* customer : queue) {
        const PotionRequest request = customer->getRequest();
        const QString pair = customer->getName() + ":" + QString::number(request.getId());
        assert(!names.contains(customer->getName()));
        assert(!requests.contains(request.getId()));
        assert(!allPairs.contains(pair)); // Never repeat the same character/request pair.
        assert(!customer->getDialogue().isEmpty());
        assert(request.getIsMalicious() == (dynamic_cast<Witch*>(customer) != nullptr));
        if (request.getIsMalicious()) ++witches;
        names.insert(customer->getName());
        requests.insert(request.getId());
        allPairs.insert(pair);
        sequence << pair;
        delete customer;
    }
    assert(witches == CustomerFactory::witchQuotaForDay(day));
    return sequence;
}

static QStringList inspectCampaign(quint32 seed, int days) {
    QRandomGenerator rng(seed);
    CustomerFactory factory;
    factory.reset(rng);
    QSet<QString> pairs;
    QStringList sequence;
    for (int day = 1; day <= days; ++day)
        sequence.append(inspectDay(factory, day, rng, pairs));
    assert(pairs.size() == (days == 2 ? 6 : 25));
    return sequence;
}

static void serveVillager(GameManager& game) {
    const PotionRequest request = game.getCurrentCustomer()->getRequest();
    // Choose the best available three distinct ingredients; favor lower prices on ties.
    double bestAccuracy = -1;
    int bestCost = 100000;
    QVector<int> best;
    for (int a = 1; a <= 10; ++a)
        for (int b = a + 1; b <= 11; ++b)
            for (int c = b + 1; c <= 12; ++c) {
                if (!game.getInventory().hasStock(a, 1) ||
                    !game.getInventory().hasStock(b, 1) ||
                    !game.getInventory().hasStock(c, 1)) continue;
                Potion potion;
                for (int id : {a,b,c}) potion.addIngredient(game.getShop().getIngredientById(id));
                const double accuracy = request.calculateAccuracy(potion);
                const int cost = potion.calculateTotalCost();
                if (accuracy > bestAccuracy || (accuracy == bestAccuracy && cost < bestCost)) {
                    bestAccuracy = accuracy;
                    bestCost = cost;
                    best = {a,b,c};
                }
            }
    assert(best.size() == 3);
    for (int id : best) game.selectIngredientForSlot(id);
    game.brewAndServePotion();
}

static void restockForNextDay(GameManager& game) {
    // Restore the healing inventory using money earned from successful
    // potions. The player can also refuse malicious requests for free.
    const int initialStock[] = {0,5,5,5,4,4,3,3,3};
    for (int id = 1; id <= 8; ++id) {
        const int cost = game.getShop().getIngredientById(id).getCost();
        while (game.getInventory().getStockCount(id) < initialStock[id]
               && game.getGold() >= cost
               && game.getShop().getAvailableStock(id) > 0)
            game.purchaseIngredient(id, 1);
    }
}

static void playToVictory(GameManager::Mode mode, quint32 seed) {
    GameManager game(seed);
    game.startNewGame(mode);
    const int days = mode == GameManager::Mode::Demo ? 2 : 5;
    const int expectedTotal = mode == GameManager::Mode::Demo ? 6 : 25;
    assert(game.getMode() == mode && game.getDayLimit() == days);
    assert(game.getGold() == 0 && game.getReputation() == 100);
    int total = 0;
    QSet<QString> pairs;
    for (int day = 1; day <= days; ++day) {
        assert(game.getCurrentDay() == day);
        assert(game.isFinalDay() == (day == days));
        assert(game.getDailyCustomerQuota() == CustomerFactory::quotaForDay(day));
        QSet<QString> names;
        QSet<int> requests;
        int witches = 0;
        while (!game.isDayOver()) {
            assert(!game.checkGameOver());
            const Customer* customer = game.getCurrentCustomer();
            assert(customer);
            const PotionRequest request = customer->getRequest();
            const QString pair = customer->getName() + ":" + QString::number(request.getId());
            assert(!names.contains(customer->getName()));
            assert(!requests.contains(request.getId()));
            assert(!pairs.contains(pair));
            names.insert(customer->getName());
            requests.insert(request.getId());
            pairs.insert(pair);
            if (request.getIsMalicious()) {
                ++witches;
                game.refuseCurrentCustomer();
            } else {
                serveVillager(game);
            }
            ++total;
            game.nextCustomer();
        }
        assert(witches == CustomerFactory::witchQuotaForDay(day));
        assert(game.getCustomersServedToday() == game.getDailyCustomerQuota());
        assert(!game.getCurrentCustomer() && !game.hasLost());
        game.endWorkDay();

        if (day < days) {
            assert(!game.checkGameOver() && !game.hasWon());
            restockForNextDay(game);
            game.startNextDay();
        } else {
            assert(game.hasWon() && game.checkGameOver());
            assert(throwsGame([&] { game.purchaseIngredient(1, 1); }));
            game.startNextDay();
            game.nextCustomer();
            assert(game.getCurrentDay() == days && !game.getCurrentCustomer());
        }
    }
    assert(total == expectedTotal && pairs.size() == expectedTotal);
    game.startNewGame();
    assert(game.getDayLimit() == 5 && game.getMode() == GameManager::Mode::Normal);
    assert(game.getCurrentDay() == 1 && game.getGold() == 0 && game.getReputation() == 100);
    assert(!game.checkGameOver() && !game.hasWon() && !game.hasLost());
}

int main() {
    // Identical seeds are reproducible; different seeds change the order.
    assert(inspectCampaign(42, 5) == inspectCampaign(42, 5));
    QSet<QString> sequences;
    for (quint32 seed = 1; seed <= 100; ++seed) {
        sequences.insert(inspectCampaign(seed, 5).join("|"));
        inspectCampaign(seed, 2);
    }
    assert(sequences.size() > 1);

    const int quotas[] = {2,4,5,6,8};
    const int witches[] = {1,1,2,2,3};
    for (int day = 1; day <= 5; ++day) {
        assert(CustomerFactory::quotaForDay(day) == quotas[day - 1]);
        assert(CustomerFactory::witchQuotaForDay(day) == witches[day - 1]);
    }
    assert(CustomerFactory::quotaForDay(0) == 0);
    assert(CustomerFactory::quotaForDay(6) == 0);

    GameManager g(42);
    assert(g.getCurrentDay() == 1 && g.getDailyCustomerQuota() == 2);
    assert(g.getGold() == 0 && g.getReputation() == 100);
    assert(!g.isDayOver() && !g.checkGameOver());
    assert(throwsGame([&] { g.purchaseIngredient(1,1); }));
    assert(throwsGame([&] { g.endWorkDay(); }));
    assert(throwsGame([&] { g.brewAndServePotion(); }));
    g.startNextDay();
    assert(g.getCurrentDay() == 1);
    const Customer* first = g.getCurrentCustomer();
    g.nextCustomer();
    assert(first == g.getCurrentCustomer());
    const int stock = g.getInventory().getStockCount(1);
    g.selectIngredientForSlot(1);
    g.removeIngredientFromSlot(0);
    assert(g.getInventory().getStockCount(1) == stock);
    while (!g.isDayOver()) {
        if (g.getCurrentCustomer()->getRequest().getIsMalicious()) g.refuseCurrentCustomer();
        else serveVillager(g);
        g.nextCustomer();
    }
    assert(!g.checkGameOver() && !g.getCurrentCustomer());
    assert(g.getCustomersServedToday() == 2 && g.getGold() > 0);
    const int gold = g.getGold();
    g.purchaseIngredient(1,1);
    assert(g.getGold() == gold - 10);
    g.startNextDay();
    assert(g.getCurrentDay() == 2 && g.getDailyCustomerQuota() == 4);
    assert(g.getCustomersServedToday() == 0 && g.getCurrentCustomer());
    assert(throwsGame([&] { g.purchaseIngredient(1,1); }));
    const PotionBook* book = g.getPotionBook();
    assert(book->getAllRequests().size() == 14);
    assert(book->getAllIngredients().size() == 12);
    assert(book->getRemediesForRequest(101).size() == 3);

    playToVictory(GameManager::Mode::Normal, 42);
    playToVictory(GameManager::Mode::Demo, 42);
    playToVictory(GameManager::Mode::Normal, 2026);
    playToVictory(GameManager::Mode::Demo, 2026);

    // Failure before the final day takes precedence over any win.
    g.startNewGame();
    for (int i = 0; i < 30 && !g.checkGameOver(); ++i) {
        if (g.isDayOver()) { g.startNextDay(); continue; }
        if (g.getCurrentCustomer()->getRequest().getIsMalicious()) {
            for (int id : {1,2,3}) g.selectIngredientForSlot(id);
            g.brewAndServePotion();
        } else {
            g.refuseCurrentCustomer();
        }
        g.nextCustomer();
    }
    assert(g.checkGameOver() && g.hasLost() && !g.hasWon());
    assert(g.getReputation() < 50);
    const int failedDay = g.getCurrentDay();
    g.startNextDay();
    assert(g.getCurrentDay() == failedDay);
    assert(throwsGame([&] { g.purchaseIngredient(1,1); }));
    g.startNewGame(GameManager::Mode::Demo);
    assert(g.getDayLimit() == 2 && !g.checkGameOver() && g.getCurrentCustomer());
    std::cout << "Normal and demo campaigns, unique pairs, victory, defeat, shop and reset passed.\n";
    return 0;
}
