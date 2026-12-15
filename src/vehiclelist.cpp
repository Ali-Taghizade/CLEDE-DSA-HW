#include <vehiclelist.hpp>
using namespace std;

// Destructor frees every vehicle node from head to tail
VehicleList::~VehicleList(){
    Node* curr = headNode;       // Start at the first vehicle node
    while(curr != nullptr){
        Node* next = curr->next; // Save next pointer before deleting curr
        delete curr;             // Free current node
        curr = next;             // Advance to next node
    }
}

// Linear scan from headNode to find the node matching the given ID
VehicleList::Node* VehicleList::findNode(const string& id) const{
    Node* curr = headNode;
    while(curr != nullptr){
        if(curr->data.id == id) return curr; // Match found
        curr = curr->next;                   // Move to next vehicle
    }
    return nullptr; // Not found
}

// Insert a new vehicle at the tail; return false if ID already exists
bool VehicleList::insert(const Vehicle& v){
    if(findNode(v.id) != nullptr) return false; // Reject duplicate vehicle ID
    Node* node = new Node(v);                   // Allocate new node
    if(tailNode == nullptr){
        headNode = tailNode = node; // Empty list case: new node is both head and tail
    }
    else{
        tailNode->next = node; // Link old tail forward to new node
        node->prev = tailNode; // Link new node backward to old tail
        tailNode = node;       // Move tailNode to the new node
    }
    count++;
    return true;
}

// Find a vehicle and return a mutable pointer to its data
Vehicle* VehicleList::find(const string& id){
    Node* node = findNode(id);
    return (node != nullptr) ? &node->data : nullptr; // Return address of Vehicle or nullptr
}

// Find a vehicle and return a read-only pointer to its data
const Vehicle* VehicleList::find(const string& id) const{
    const Node* node = findNode(id);
    return (node != nullptr) ? &node->data : nullptr;
}

// Update vehicle availability state and assigned request ID
bool VehicleList::updateStatus(const string& id, VehicleState state, const string& assignedReqId){
    Node* node = findNode(id);
    if(node == nullptr) return false; // Vehicle does not exist
    node->data.state = state;
    node->data.assignedRequestId = assignedReqId;
    return true;
}

// Update the vehicle's current map vertex after completing a request
bool VehicleList::updateLocation(const string& id, const string& vertex){
    Node* node = findNode(id);
    if(node == nullptr) return false; // Vehicle does not exist
    node->data.currentVertex = vertex;
    return true;
}

// Unlink and delete a vehicle node by ID
bool VehicleList::remove(const string& id){
    Node* node = findNode(id);
    if(node == nullptr) return false; // Vehicle not found

    // Connect previous node to next node, or update headNode if removing the first node
    if(node->prev != nullptr) node->prev->next = node->next;
    else headNode = node->next;

    // Connect next node back to previous node, or update tailNode if removing the last node
    if(node->next != nullptr) node->next->prev = node->prev;
    else tailNode = node->prev;

    delete node; // Free the unlinked node
    count--;     // Decrease vehicle count
    return true;
}

// Return headNode so the dispatcher can iterate over all vehicles
VehicleList::Node* VehicleList::head() const{
    return headNode;
}

// Return total number of vehicles
int VehicleList::size() const{
    return count;
}

// Return true if the vehicle list is empty
bool VehicleList::isEmpty() const{
    return count == 0;
}

// Print all vehicles with location, capabilities, and current state
void VehicleList::printAll(ostream& os) const{
    if(headNode == nullptr){
        os << "No vehicles.\n";
        return;
    }
    const Node* curr = headNode;
    while(curr != nullptr){
        const Vehicle& v = curr->data;
        os << "Vehicle " << v.id
           << " | loc=" << v.currentVertex
           << " | routine=" << (v.canRoutine ? "yes" : "no")
           << " | emergency=" << (v.canEmergency ? "yes" : "no")
           << " | state=" << toString(v.state);
        if(v.state == VehicleState::Busy){
            os << " | assigned=" << v.assignedRequestId;
        }
        os << "\n";
        curr = curr->next; // Move to next vehicle
    }
}
