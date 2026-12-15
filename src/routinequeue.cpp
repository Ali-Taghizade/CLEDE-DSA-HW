#include <routinequeue.hpp>
using namespace std;

// Frees any remaining queued request ID nodes
RoutineQueue::~RoutineQueue(){
    Node* curr = headNode;
    while(curr != nullptr){
        Node* next = curr->next;
        delete curr;
        curr = next;
    }
}

// Adds a requestId to the back (tail) of the FIFO queue in O(1)
void RoutineQueue::enqueue(const string& requestId){
    Node* node = new Node(requestId);
    if(tailNode == nullptr){
        headNode = tailNode = node;
    }
    else{
        tailNode->next = node;
        node->prev = tailNode;
        tailNode = node;
    }
    count++;
}

// Removes and returns the front (head) requestId in O(1); returns false if empty
bool RoutineQueue::dequeue(string& outRequestId){
    if(headNode == nullptr) return false;
    Node* node = headNode;
    outRequestId = node->requestId;
    headNode = node->next;
    if(headNode != nullptr) headNode->prev = nullptr;
    else tailNode = nullptr;
    delete node;
    count--;
    return true;
}

// Peeks at the front requestId without removing it
bool RoutineQueue::front(string& outRequestId) const{
    if(headNode == nullptr) return false;
    outRequestId = headNode->requestId;
    return true;
}

// Removes a cancelled request from anywhere in the queue by relinking prev/next
bool RoutineQueue::removeById(const string& requestId){
    Node* curr = headNode;
    while(curr != nullptr){
        if(curr->requestId == requestId){
            if(curr->prev != nullptr) curr->prev->next = curr->next;
            else headNode = curr->next;

            if(curr->next != nullptr) curr->next->prev = curr->prev;
            else tailNode = curr->prev;

            delete curr;
            count--;
            return true;
        }
        curr = curr->next;
    }
    return false;
}

RoutineQueue::Node* RoutineQueue::head() const{
    return headNode;
}

int RoutineQueue::size() const{
    return count;
}

bool RoutineQueue::isEmpty() const{
    return count == 0;
}
