#include <routinequeue.hpp>
using namespace std;

// Free any nodes still left in the queue
RoutineQueue::~RoutineQueue(){
    Node* curr = headNode;
    while(curr != nullptr){
        Node* next = curr->next;
        delete curr;
        curr = next;
    }
}

// Push a new request ID to the tail of the queue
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

// Remove the head node and copy its request ID into outRequestId
bool RoutineQueue::dequeue(string& outRequestId){
    if(headNode == nullptr) return false;
    Node* node = headNode;
    outRequestId = node->requestId;
    headNode = node->next;
    // Clear tailNode as well if the last element was just removed
    if(headNode != nullptr) headNode->prev = nullptr;
    else tailNode = nullptr;
    delete node;
    count--;
    return true;
}

// Read the front request ID without modifying the queue
bool RoutineQueue::front(string& outRequestId) const{
    if(headNode == nullptr) return false;
    outRequestId = headNode->requestId;
    return true;
}

// Remove a cancelled or dispatched request from any position in the list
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
