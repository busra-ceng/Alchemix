#undef NDEBUG
#include <cassert>
#include <iostream>
#include <set>
#include <utility>
#include "../src/game/CampaignRules.h"

static void checkPool(bool witch, int days) {
    const int size = witch ? 4 : 10;
    std::set<std::pair<int, int>> pairs;
    int total = 0;
    for (int day = 1; day <= days; ++day) {
        const int count = witch ? CampaignRules::witchQuotaForDay(day)
            : CampaignRules::quotaForDay(day) - CampaignRules::witchQuotaForDay(day);
        std::set<int> dailyNames, dailyRequests;
        assert(CampaignRules::poolOffset(day, witch) == total);
        for (int i = 0; i < count; ++i) {
            const int position = total + i;
            const int name = CampaignRules::namePosition(position, size);
            const int request = CampaignRules::requestPosition(position, size);
            assert(dailyNames.insert(name).second);
            assert(dailyRequests.insert(request).second);
            assert(pairs.insert({name, request}).second);
        }
        total += count;
    }
    assert(total == (days == 2 ? (witch ? 2 : 4) : (witch ? 9 : 16)));
}

int main() {
    const int quota[] = {2,4,5,6,8};
    const int witches[] = {1,1,2,2,3};
    for (int day = 1; day <= 5; ++day) {
        assert(CampaignRules::quotaForDay(day) == quota[day - 1]);
        assert(CampaignRules::witchQuotaForDay(day) == witches[day - 1]);
    }
    assert(CampaignRules::quotaForDay(0) == 0);
    assert(CampaignRules::quotaForDay(6) == 0);
    for (int days : {CampaignRules::demoDays(), CampaignRules::normalDays()}) {
        checkPool(false, days);
        checkPool(true, days);
        // 50 is inclusive, defeat takes precedence, and a final day
        // cannot count as a victory while customers are still waiting.
        for (int rep = 0; rep <= 100; ++rep) {
            assert(CampaignRules::hasLost(rep) == (rep < 50));
            assert(CampaignRules::hasWon(rep, 50, days, days, true) == (rep >= 50));
            assert(!CampaignRules::hasWon(rep, 50, days, days, false));
            assert(!CampaignRules::hasWon(rep, 50, days - 1, days, true));
        }
    }
    std::cout << "Campaign schedule, unique pairs and win/loss boundaries passed.\n";
}
