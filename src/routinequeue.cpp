#include <routinequeue.hpp>
using namespace std;

// Destructor frees any remaining nodes in the queue
RoutineQueue::~RoutineQueue(){
    Node* curr = headNode;       // Start from the front of the queue
    while(curr != nullptr){
        Node* next = curr->next; // Save next pointer before deleting curr
        delete curr;             // Free current node
        curr = next;             // Move to next node
    }
}

// Append a request ID to the tail of the FIFO queue
void RoutineQueue::enqueue(const string& requestId){
    Node* node = new Node(requestId); // Allocate new queue node
    if(tailNode == nullptr){
        headNode = tailNode = node; // Empty queue case: new node is both front and back
    }
    else{
        tailNode->next = node; // Link old tail forward to new node
        node->prev = tailNode; // Link new node backward to old tail
        tailNode = node;       // Update tailNode to the new node
    }
    count++;
}

// Remove the front node and return its request ID via outRequestId
bool RoutineQueue::dequeue(string& outRequestId){
    if(headNode == nullptr) return false; // Queue is empty
    Node* node = headNode;                // Hold the front node to delete it
    outRequestId = node->requestId;       // Copy its request ID out
    headNode = node->next;                // Advance headNode to the second node
    if(headNode != nullptr) headNode->prev = nullptr; // Clear dangling prev pointer on new head
    else tailNode = nullptr;              // If queue became empty, reset tailNode too
    delete node;                          // Free the removed front node
    count--;
    return true;
}

// Copy the front request ID without removing the node
bool RoutineQueue::front(string& outRequestId) const{
    if(headNode == nullptr) return false; // Queue is empty
    outRequestId = headNode->requestId;
    return true;
}

// Remove a specific request ID from any position in the queue
bool RoutineQueue::removeById(const string& requestId){
    Node* curr = headNode;
    while(curr != nullptr){
        if(curr->requestId == requestId){
            // Relink left neighbor or update headNode if removing the front
            if(curr->prev != nullptr) curr->prev->next = curr->next;
            else headNode = curr->next;

            // Relink right neighbor or update tailNode if removing the back
            if(curr->next != nullptr) curr->next->prev = curr->prev;
            else tailNode = curr->prev;

            delete curr; // Free the removed node
            count--;
            return true;
        }
        curr = curr->next; // Keep searching
    }
    return false; // ID was not in the queue
}

// Return headNode so the dispatcher can scan past unserviceable requests
RoutineQueue::Node* RoutineQueue::head() const{
    return headNode;
}

// Return number of queued requests
int RoutineQueue::size() const{
    return count;
}

// Return true when the queue has no elements
bool RoutineQueue::isEmpty() const{
    return count == 0;
}
