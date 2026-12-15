#ifndef ROUTINEQUEUE
#define ROUTINEQUEUE

#include <string>

// This class implements a FIFO queue for pending routine requests using a doubly linked list
class RoutineQueue{
    public:

    // Each node stores only requestId so RequestStore stays the single source of truth
    struct Node{
        std::string requestId; // This stores the ID of the pending routine request
        Node* prev = nullptr;  // This points to the previous node in the queue
        Node* next = nullptr;  // This points to the next node in the queue

        Node(const std::string& id) : requestId(id){} // This constructs a node with the request ID
    };

    private:

    Node* headNode = nullptr; // This points to the front of the queue where the oldest request sits
    Node* tailNode = nullptr; // This points to the back of the queue where new requests are added
    int count = 0;            // This tracks the number of queued routine requests

    public:

    RoutineQueue() = default;
    ~RoutineQueue(); // This destructor frees all remaining nodes on destruction

    // Copying is disabled so two queues never share and double-free the same nodes
    RoutineQueue(const RoutineQueue&) = delete;
    RoutineQueue& operator=(const RoutineQueue&) = delete;

    void enqueue(const std::string& requestId);     // This adds a request ID to the back
    bool dequeue(std::string& outRequestId);        // This removes and returns the front request ID
    bool front(std::string& outRequestId) const;    // This reads the front request ID without removing it
    bool removeById(const std::string& requestId);  // This removes a cancelled or dispatched request from anywhere

    Node* head() const;   // This exposes headNode so the dispatcher can skip unreachable requests
    int size() const;     // This returns the number of queued requests
    bool isEmpty() const; // This returns true if the queue is empty
};

#endif
