#ifndef EMERGENCYHEAP
#define EMERGENCYHEAP

#include <string>
#include <vector>

struct EmergencyEntry{
    std::string requestId;
    int urgency = 0;
    int arrivalSeq = 0;
};

class EmergencyHeap{
    private:

    std::vector<EmergencyEntry> heap;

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
