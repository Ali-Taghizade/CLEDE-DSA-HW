#ifndef EMERGENCYHEAP
#define EMERGENCYHEAP

#include <string>
#include <vector>

// Priority entry stored inside EmergencyHeap
struct EmergencyEntry{
    std::string requestId;
    int urgency = 0;
    int arrivalSeq = 0;
};

// Binary max-heap prioritizing higher urgency, then earlier arrivalSeq on ties
class EmergencyHeap{
    private:

    std::vector<EmergencyEntry> heap;

    // Returns true if 'a' has strictly higher dispatch priority than 'b'
    static bool higherPriority(const EmergencyEntry& a, const EmergencyEntry& b);
    void siftUp(int idx);
    void siftDown(int idx);

    public:

    EmergencyHeap() = default;

    void push(const std::string& requestId, int urgency, int arrivalSeq);
    void push(const EmergencyEntry& entry);
    bool pop(EmergencyEntry& outEntry);
    bool top(EmergencyEntry& outEntry) const;
    bool removeById(const std::string& requestId);

    int size() const;
    bool isEmpty() const;
};

#endif
