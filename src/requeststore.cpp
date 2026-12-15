#include <requeststore.hpp>
using namespace std;

// Destructor frees all stored request nodes from head to tail
RequestStore::~RequestStore(){
    Node* curr = headNode;       // Start from the earliest request
    while(curr != nullptr){
        Node* next = curr->next; // Save next pointer before deleting curr
        delete curr;             // Free current node
        curr = next;             // Advance to next node
    }
}

// Linear scan from headNode to find a request node by ID
RequestStore::Node* RequestStore::findNode(const string& id) const{
    Node* curr = headNode;
    while(curr != nullptr){
        if(curr->data.id == id) return curr; // Match found
        curr = curr->next;                   // Move to next request
    }
    return nullptr; // Not found
}

// Append a new request at the tail to keep arrival order; reject duplicates
bool RequestStore::insert(const Request& req){
    if(findNode(req.id) != nullptr) return false; // Reject duplicate request ID
    Node* node = new Node(req);                   // Allocate new node
    if(tailNode == nullptr){
        headNode = tailNode = node; // Empty store case: new node is both head and tail
    }
    else{
        tailNode->next = node; // Link old tail forward to new node
        node->prev = tailNode; // Link new node backward to old tail
        tailNode = node;       // Update tailNode to the new node
    }
    count++;
    return true;
}

// Return a mutable pointer so the dispatcher can change request state in place
Request* RequestStore::find(const string& id){
    Node* node = findNode(id);
    return (node != nullptr) ? &node->data : nullptr;
}

// Return a read-only pointer to a request by ID
const Request* RequestStore::find(const string& id) const{
    const Node* node = findNode(id);
    return (node != nullptr) ? &node->data : nullptr;
}

// Return total number of requests stored
int RequestStore::size() const{
    return count;
}

// Return true if no requests have been added
bool RequestStore::isEmpty() const{
    return count == 0;
}

// Print all requests in arrival order from headNode to tailNode
void RequestStore::printAll(ostream& os) const{
    if(headNode == nullptr){
        os << "No requests.\n";
        return;
    }
    const Node* curr = headNode;
    while(curr != nullptr){
        const Request& r = curr->data;
        os << "Request " << r.id
           << " | seq=" << r.arrivalSeq
           << " | type=" << toString(r.type)
           << " | dest=" << r.destination;
        if(r.type == RequestType::Routine) os << " | pkg=" << r.packageId;
        else os << " | urgency=" << r.urgency;
        os << " | state=" << toString(r.state);
        if(!r.assignedVehicleId.empty()) os << " | vehicle=" << r.assignedVehicleId;
        os << "\n";
        curr = curr->next; // Move to next request
    }
}
