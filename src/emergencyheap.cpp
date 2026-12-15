#include <emergencyheap.hpp>
#include <utility>
using namespace std;

// Comparator: higher urgency wins; ties break by earlier arrivalSeq (FIFO among equal urgency)
bool EmergencyHeap::higherPriority(const EmergencyEntry& a, const EmergencyEntry& b){
    if(a.urgency != b.urgency) return a.urgency > b.urgency;
    return a.arrivalSeq < b.arrivalSeq;
}

// Restores max-heap property upward after insertion
void EmergencyHeap::siftUp(int idx){
    while(idx > 0){
        int parent = (idx - 1) / 2;
        if(higherPriority(heap[idx], heap[parent])){
            swap(heap[idx], heap[parent]);
            idx = parent;
        }
        else break;
    }
}

// Restores max-heap property downward after root removal
void EmergencyHeap::siftDown(int idx){
    int n = (int)heap.size();
    while(true){
        int left = 2 * idx + 1;
        int right = 2 * idx + 2;
        int best = idx;

        if(left < n && higherPriority(heap[left], heap[best])) best = left;
        if(right < n && higherPriority(heap[right], heap[best])) best = right;

        if(best != idx){
            swap(heap[idx], heap[best]);
            idx = best;
        }
        else break;
    }
}

void EmergencyHeap::push(const string& requestId, int urgency, int arrivalSeq){
    push(EmergencyEntry{requestId, urgency, arrivalSeq});
}

void EmergencyHeap::push(const EmergencyEntry& entry){
    heap.push_back(entry);
    siftUp((int)heap.size() - 1);
}

// Extracts the highest-priority emergency entry in O(log N)
bool EmergencyHeap::pop(EmergencyEntry& outEntry){
    if(heap.empty()) return false;
    outEntry = heap[0];
    if(heap.size() > 1){
        heap[0] = heap.back();
        heap.pop_back();
        siftDown(0);
    }
    else{
        heap.pop_back();
    }
    return true;
}

bool EmergencyHeap::top(EmergencyEntry& outEntry) const{
    if(heap.empty()) return false;
    outEntry = heap[0];
    return true;
}

// Removes a cancelled emergency by swapping with the last element and re-heapifying
bool EmergencyHeap::removeById(const string& requestId){
    int n = (int)heap.size();
    int foundIdx = -1;
    for(int i = 0; i < n; i++){
        if(heap[i].requestId == requestId){
            foundIdx = i;
            break;
        }
    }
    if(foundIdx == -1) return false;

    int lastIdx = n - 1;
    if(foundIdx == lastIdx){
        heap.pop_back();
        return true;
    }

    heap[foundIdx] = heap[lastIdx];
    heap.pop_back();
    siftUp(foundIdx);
    siftDown(foundIdx);
    return true;
}

int EmergencyHeap::size() const{
    return (int)heap.size();
}

bool EmergencyHeap::isEmpty() const{
    return heap.empty();
}
