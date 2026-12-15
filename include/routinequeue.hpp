#ifndef ROUTINEQUEUE
#define ROUTINEQUEUE

#include <string>

// FIFO queue for routine requests built on a custom doubly linked list
class RoutineQueue{
    public:

    // Stores only the request ID so RequestStore stays the single source of truth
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
    // Frees all remaining nodes when the queue is destroyed
    ~RoutineQueue();

    // Disallow copying to avoid double-free on node pointers
    RoutineQueue(const RoutineQueue&) = delete;
    RoutineQueue& operator=(const RoutineQueue&) = delete;

    // Pushes a request ID to the back of the queue
    void enqueue(const std::string& requestId);
    // Pops the front request ID into outRequestId; returns false if empty
    bool dequeue(std::string& outRequestId);
    // Reads the front request ID without removing it
    bool front(std::string& outRequestId) const;
    // Removes a cancelled request from any position in the queue
    bool removeById(const std::string& requestId);

    // Exposes headNode so the dispatcher can skip unserviceable requests in order
    Node* head() const;
    int size() const;
    bool isEmpty() const;
};

#endif
