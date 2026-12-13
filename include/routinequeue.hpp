#ifndef ROUTINEQUEUE
#define ROUTINEQUEUE

#include <string>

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

    RoutineQueue(const RoutineQueue&) = delete;
    RoutineQueue& operator=(const RoutineQueue&) = delete;

    void enqueue(const std::string& requestId);
    bool dequeue(std::string& outRequestId);
    bool front(std::string& outRequestId) const;
    bool removeById(const std::string& requestId);

    Node* head() const;
    int size() const;
    bool isEmpty() const;
};

#endif
