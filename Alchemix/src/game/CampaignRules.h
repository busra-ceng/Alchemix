#ifndef CAMPAIGNRULES_H
#define CAMPAIGNRULES_H

// Pure campaign rules shared by the Qt game and the standalone rule test.
// No GUI, resource or Qt dependency.
namespace CampaignRules {
constexpr int normalDays() { return 5; }
constexpr int demoDays() { return 2; }

inline int quotaForDay(int day) {
    static const int quotas[] = {2, 4, 5, 6, 8};
    return day >= 1 && day <= normalDays() ? quotas[day - 1] : 0;
}

inline int witchQuotaForDay(int day) {
    static const int witches[] = {1, 1, 2, 2, 3};
    return day >= 1 && day <= normalDays() ? witches[day - 1] : 0;
}

inline int poolOffset(int day, bool witch) {
    int offset = 0;
    for (int prior = 1; prior < day; ++prior)
        offset += witch ? witchQuotaForDay(prior)
                        : quotaForDay(prior) - witchQuotaForDay(prior);
    return offset;
}

// Rotate the request permutation after each complete pass of a name pool.
// With the current ten- and four-element pools and five-day schedule,
// all daily names, daily requests and campaign-wide pairs are distinct.
inline int namePosition(int position, int size) { return position % size; }
inline int requestPosition(int position, int size) {
    return (namePosition(position, size) + position / size) % size;
}

inline bool hasLost(int reputation, int minimum = 50) {
    return reputation < minimum;
}
inline bool hasWon(int reputation, int minimum, int day, int limit, bool dayOver) {
    return !hasLost(reputation, minimum) && day == limit && dayOver;
}
} // namespace CampaignRules

#endif
