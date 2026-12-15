#include <bonuses.hpp>
using namespace std;

// Tie-breaking comparator for B-4: earliest finish time, then start, then ID
static bool windowBefore(const ServiceWindow& a, const ServiceWindow& b){
    if(a.end != b.end) return a.end < b.end;
    if(a.start != b.start) return a.start < b.start;
    return a.id < b.id;
}

static void mergeWindows(vector<ServiceWindow>& arr, vector<ServiceWindow>& buf, int left, int mid, int right){
    int i = left;
    int j = mid + 1;
    int k = left;

    while(i <= mid && j <= right){
        if(windowBefore(arr[i], arr[j])) buf[k++] = arr[i++];
        else buf[k++] = arr[j++];
    }
    while(i <= mid) buf[k++] = arr[i++];
    while(j <= right) buf[k++] = arr[j++];

    for(int idx = left; idx <= right; idx++){
        arr[idx] = buf[idx];
    }
}

// Custom merge sort for service windows in O(N log N) without std::sort
static void mergeSortWindows(vector<ServiceWindow>& arr, vector<ServiceWindow>& buf, int left, int right){
    if(left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSortWindows(arr, buf, left, mid);
    mergeSortWindows(arr, buf, mid + 1, right);
    mergeWindows(arr, buf, left, mid, right);
}

// B-3: 0/1 Knapsack bottom-up DP (dp[i][cap] = max value using first i items within cap)
LoadPlanResult solvePackageLoading(int capacity, const vector<LoadItem>& items){
    LoadPlanResult result;
    int n = (int)items.size();
    if(n == 0 || capacity < 0) return result;

    vector<vector<int>> dp(n + 1, vector<int>(capacity + 1, 0));

    for(int i = 1; i <= n; i++){
        int w = items[i - 1].weight;
        int v = items[i - 1].value;
        for(int cap = 0; cap <= capacity; cap++){
            dp[i][cap] = dp[i - 1][cap];
            if(w <= cap){
                int take = dp[i - 1][cap - w] + v;
                if(take > dp[i][cap]) dp[i][cap] = take;
            }
        }
    }

    result.maxValue = dp[n][capacity];

    // Backtrack through the DP table to recover the selected item IDs in original order
    vector<string> revSelected;
    int rem = capacity;
    for(int i = n; i >= 1; i--){
        int w = items[i - 1].weight;
        int v = items[i - 1].value;
        if(w <= rem && dp[i][rem] == dp[i - 1][rem - w] + v &&
           (dp[i][rem] != dp[i - 1][rem] || w == 0)){
            revSelected.push_back(items[i - 1].id);
            result.totalWeight += w;
            rem -= w;
        }
    }

    result.selectedIds.reserve(revSelected.size());
    for(int i = (int)revSelected.size() - 1; i >= 0; i--){
        result.selectedIds.push_back(revSelected[i]);
    }
    return result;
}

// B-4: Greedy interval scheduling; touching endpoints (start >= lastEnd) are non-overlapping
vector<ServiceWindow> solveServiceWindows(const vector<ServiceWindow>& windows){
    vector<ServiceWindow> sorted = windows;
    int n = (int)sorted.size();
    if(n == 0) return {};

    vector<ServiceWindow> buf(n);
    mergeSortWindows(sorted, buf, 0, n - 1);

    vector<ServiceWindow> selected;
    selected.push_back(sorted[0]);
    int lastEnd = sorted[0].end;

    for(int i = 1; i < n; i++){
        if(sorted[i].start >= lastEnd){
            selected.push_back(sorted[i]);
            lastEnd = sorted[i].end;
        }
    }
    return selected;
}
