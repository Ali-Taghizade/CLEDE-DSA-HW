#ifndef ROUTINEQUEUE
#define ROUTINEQUEUE

#include <string>

// FIFO queue for pending routine requests built on a doubly linked list
class RoutineQueue{
    public:

    // Stores only requestId so RequestStore stays the single source of truth
    struct Node{
        std::string requestId; // ID of the pending routine request
        Node* prev = nullptr;  // Pointer to the previous node in the queue
        Node* next = nullptr;  // Pointer to the next node in the queue

        Node(const std::string& id) : requestId(id){} // Construct node with request ID
    };

    private:

    Node* headNode = nullptr; // Front of the queue where the oldest request sits
    Node* tailNode = nullptr; // Back of the queue where new requests are added
    int count = 0;            // Number of queued routine requests

    public:

    RoutineQueue() = default;
    ~RoutineQueue(); // Frees all remaining nodes on destruction

    // Disable copying so two queues never share and double-free the same nodes
    RoutineQueue(const RoutineQueue&) = delete;
    RoutineQueue& operator=(const RoutineQueue&) = delete;

    void enqueue(const std::string& requestId);     // Add request ID to the back
    bool dequeue(std::string& outRequestId);        // Remove and return front request ID
    bool front(std::string& outRequestId) const;    // Read front request ID without removing
    bool removeById(const std::string& requestId);  // Remove a cancelled or dispatched request from anywhere

    Node* head() const;   // Expose headNode so dispatcher can skip unreachable requests
    int size() const;     // Return number of queued requests
    bool isEmpty() const; // Return true if queue is empty
};

#endif
