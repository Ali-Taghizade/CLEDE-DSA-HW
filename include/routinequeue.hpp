#ifndef ROUTINEQUEUE
#define ROUTINEQUEUE

#include <string>

// FIFO queue for routine requests implemented on a doubly linked list.
// Stores only requestId (not full Request) so RequestStore remains the single source of truth,
// and supports O(1) middle removal on CANCEL via prev/next pointers.
class RoutineQueue{
    public:

    struct Node{
        std::string requestId;
        Node* prev = nullptr;
        Node* next = nullptr;

        Node(const std::string& id) : requestId(id){}
    };

    private:

    Node* headNode = nullptr;
    Node* tailNode = nullptr;
    int count = 0;

    public:

    RoutineQueue() = default;
    ~RoutineQueue();

    // Disable copying to avoid double-free on shared node pointers
    RoutineQueue(const RoutineQueue&) = delete;
    RoutineQueue& operator=(const RoutineQueue&) = delete;

    void enqueue(const std::string& requestId);
    bool dequeue(std::string& outRequestId);
    bool front(std::string& outRequestId) const;
    // Removes a cancelled request from any position in the queue
    bool removeById(const std::string& requestId);

    Node* head() const;
    int size() const;
    bool isEmpty() const;
};

#endif
