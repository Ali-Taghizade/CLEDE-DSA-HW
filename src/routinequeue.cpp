#include <routinequeue.hpp>
using namespace std;

// The destructor frees any remaining nodes in the queue
RoutineQueue::~RoutineQueue(){
    Node* curr = headNode;       // We start from the front of the queue
    while(curr != nullptr){
        Node* next = curr->next; // We save the next pointer before deleting curr
        delete curr;             // This frees the current node
        curr = next;             // We move to the next node
    }
}

// This appends a request ID to the tail of the FIFO queue
void RoutineQueue::enqueue(const string& requestId){
    Node* node = new Node(requestId); // This allocates a new queue node
    if(tailNode == nullptr){
        headNode = tailNode = node; // When the queue is empty, the new node is both front and back
    }
    else{
        tailNode->next = node; // The old tail points forward to the new node
        node->prev = tailNode; // The new node points backward to the old tail
        tailNode = node;       // The tailNode pointer moves to the new node
    }
    count++;
}

// This removes the front node and copies its request ID into outRequestId
bool RoutineQueue::dequeue(string& outRequestId){
    if(headNode == nullptr) return false; // The queue is empty
    Node* node = headNode;                // We hold the front node so we can delete it
    outRequestId = node->requestId;       // We copy its request ID into the output parameter
    headNode = node->next;                // We advance headNode to the second node
    if(headNode != nullptr) headNode->prev = nullptr; // The new head no longer has a previous node
    else tailNode = nullptr;              // If the queue became empty, we reset tailNode as well
    delete node;                          // This frees the removed front node
    count--;
    return true;
}

// This copies the front request ID without removing the node
bool RoutineQueue::front(string& outRequestId) const{
    if(headNode == nullptr) return false; // The queue is empty
    outRequestId = headNode->requestId;
    return true;
}

// This removes a specific request ID from any position in the queue
bool RoutineQueue::removeById(const string& requestId){
    Node* curr = headNode;
    while(curr != nullptr){
        if(curr->requestId == requestId){
            // We relink the left neighbor, or update headNode if removing the front
            if(curr->prev != nullptr) curr->prev->next = curr->next;
            else headNode = curr->next;

            // We relink the right neighbor, or update tailNode if removing the back
            if(curr->next != nullptr) curr->next->prev = curr->prev;
            else tailNode = curr->prev;

            delete curr; // This frees the removed node
            count--;
            return true;
        }
        curr = curr->next; // We keep searching forward
    }
    return false; // The ID was not in the queue
}

// This returns headNode so the dispatcher can scan past unserviceable requests
RoutineQueue::Node* RoutineQueue::head() const{
    return headNode;
}

// This returns the number of queued requests
int RoutineQueue::size() const{
    return count;
}

// This returns true when the queue has no elements
bool RoutineQueue::isEmpty() const{
    return count == 0;
}
