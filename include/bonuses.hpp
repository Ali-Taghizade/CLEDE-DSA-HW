#ifndef BONUSES
#define BONUSES

#include <string>
#include <vector>

struct LoadItem{
    std::string id;
    int weight = 0;
    int value = 0;
};

struct LoadPlanResult{
    int maxValue = 0;
    int totalWeight = 0;
    std::vector<std::string> selectedIds;
};

struct ServiceWindow{
    std::string id;
    int start = 0;
    int end = 0;
};

// B-3: 0/1 package loading using dynamic programming
LoadPlanResult solvePackageLoading(int capacity, const std::vector<LoadItem>& items);

// B-4: Greedy service windows using earliest-finish-time order
// Tie-break order: end ascending, then start ascending, then id ascending
// Endpoint rule: touching endpoints are allowed (next.start >= prev.end)
std::vector<ServiceWindow> solveServiceWindows(const std::vector<ServiceWindow>& windows);

#endif
