#include <requeststore.hpp>
using namespace std;

// The destructor frees all stored request nodes from head to tail
RequestStore::~RequestStore(){
    Node* curr = headNode;       // It starts from the earliest request
    while(curr != nullptr){
        Node* next = curr->next; // This saves the next pointer before deleting curr
        delete curr;             // This frees the current node
        curr = next;             // It advances to the next node
    }
}

// This performs a linear scan from headNode to find a request node by ID
RequestStore::Node* RequestStore::findNode(const string& id) const{
    Node* curr = headNode;
    while(curr != nullptr){
        if(curr->data.id == id) return curr; // It returns the node when the ID matches
        curr = curr->next;                   // Otherwise it moves to the next request
    }
    return nullptr; // It returns nullptr if no request matched
}

// This appends a new request at the tail to keep arrival order and rejects duplicates
bool RequestStore::insert(const Request& req){
    if(findNode(req.id) != nullptr) return false; // This rejects a duplicate request ID
    Node* node = new Node(req);                   // This allocates a new node on the heap
    if(tailNode == nullptr){
        headNode = tailNode = node; // When the store is empty, the new node is both head and tail
    }
    else{
        tailNode->next = node; // The old tail points forward to the new node
        node->prev = tailNode; // The new node points backward to the old tail
        tailNode = node;       // The tailNode pointer moves to the new node
    }
    count++;
    return true;
}

// This returns a mutable pointer so the dispatcher can change request state in place
Request* RequestStore::find(const string& id){
    Node* node = findNode(id);
    return (node != nullptr) ? &node->data : nullptr;
}

// This returns a read-only pointer to a request by ID
const Request* RequestStore::find(const string& id) const{
    const Node* node = findNode(id);
    return (node != nullptr) ? &node->data : nullptr;
}

// This returns the total number of requests stored
int RequestStore::size() const{
    return count;
}

// This returns true if no requests have been added
bool RequestStore::isEmpty() const{
    return count == 0;
}

// This prints all requests in arrival order from headNode to tailNode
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
        curr = curr->next; // It moves to the next request
    }
}
