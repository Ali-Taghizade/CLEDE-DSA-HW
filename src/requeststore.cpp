#include <requeststore.hpp>
using namespace std;

// Frees all stored request nodes on destruction
RequestStore::~RequestStore(){
    Node* curr = headNode;
    while(curr != nullptr){
        Node* next = curr->next;
        delete curr;
        curr = next;
    }
}

// Linear search for a request node by ID in O(N) time
RequestStore::Node* RequestStore::findNode(const string& id) const{
    Node* curr = headNode;
    while(curr != nullptr){
        if(curr->data.id == id) return curr;
        curr = curr->next;
    }
    return nullptr;
}

// Appends a new request at the tail to preserve arrival order; rejects duplicates
bool RequestStore::insert(const Request& req){
    if(findNode(req.id) != nullptr) return false;
    Node* node = new Node(req);
    if(tailNode == nullptr){
        headNode = tailNode = node;
    }
    else{
        tailNode->next = node;
        node->prev = tailNode;
        tailNode = node;
    }
    count++;
    return true;
}

Request* RequestStore::find(const string& id){
    Node* node = findNode(id);
    return (node != nullptr) ? &node->data : nullptr;
}

const Request* RequestStore::find(const string& id) const{
    const Node* node = findNode(id);
    return (node != nullptr) ? &node->data : nullptr;
}

int RequestStore::size() const{
    return count;
}

bool RequestStore::isEmpty() const{
    return count == 0;
}

// Prints all requests in arrival order from head to tail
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
        curr = curr->next;
    }
}
