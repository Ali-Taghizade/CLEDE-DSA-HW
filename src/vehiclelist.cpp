#include <vehiclelist.hpp>
using namespace std;

// The destructor frees every vehicle node from head to tail
VehicleList::~VehicleList(){
    Node* curr = headNode;       // It starts at the first vehicle node
    while(curr != nullptr){
        Node* next = curr->next; // This saves the next pointer before deleting curr
        delete curr;             // This frees the current node
        curr = next;             // It advances to the next node
    }
}

// This performs a linear scan from headNode to find the node matching the given ID
VehicleList::Node* VehicleList::findNode(const string& id) const{
    Node* curr = headNode;
    while(curr != nullptr){
        if(curr->data.id == id) return curr; // It returns the node as soon as the ID matches
        curr = curr->next;                   // Otherwise it moves to the next vehicle
    }
    return nullptr; // It returns nullptr if no vehicle matched
}

// This inserts a new vehicle at the tail and returns false if the ID already exists
bool VehicleList::insert(const Vehicle& v){
    if(findNode(v.id) != nullptr) return false; // This rejects a duplicate vehicle ID
    Node* node = new Node(v);                   // This allocates a new node on the heap
    if(tailNode == nullptr){
        headNode = tailNode = node; // When the list is empty, the new node is both head and tail
    }
    else{
        tailNode->next = node; // The old tail points forward to the new node
        node->prev = tailNode; // The new node points backward to the old tail
        tailNode = node;       // The tailNode pointer moves to the new node
    }
    count++;
    return true;
}

// This finds a vehicle and returns a mutable pointer to its data
Vehicle* VehicleList::find(const string& id){
    Node* node = findNode(id);
    return (node != nullptr) ? &node->data : nullptr; // This returns the address of Vehicle or nullptr
}

// This finds a vehicle and returns a read-only pointer to its data
const Vehicle* VehicleList::find(const string& id) const{
    const Node* node = findNode(id);
    return (node != nullptr) ? &node->data : nullptr;
}

// This updates the vehicle's availability state and assigned request ID
bool VehicleList::updateStatus(const string& id, VehicleState state, const string& assignedReqId){
    Node* node = findNode(id);
    if(node == nullptr) return false; // The vehicle does not exist
    node->data.state = state;
    node->data.assignedRequestId = assignedReqId;
    return true;
}

// This updates the vehicle's current map vertex after completing a request
bool VehicleList::updateLocation(const string& id, const string& vertex){
    Node* node = findNode(id);
    if(node == nullptr) return false; // The vehicle does not exist
    node->data.currentVertex = vertex;
    return true;
}

// This unlinks and deletes a vehicle node by ID
bool VehicleList::remove(const string& id){
    Node* node = findNode(id);
    if(node == nullptr) return false; // The vehicle was not found

    // This connects the left neighbor to the right neighbor, or updates headNode if removing the first node
    if(node->prev != nullptr) node->prev->next = node->next;
    else headNode = node->next;

    // This connects the right neighbor back to the left neighbor, or updates tailNode if removing the last node
    if(node->next != nullptr) node->next->prev = node->prev;
    else tailNode = node->prev;

    delete node; // This frees the unlinked node
    count--;     // This decreases the vehicle count
    return true;
}

// This returns headNode so the dispatcher can iterate over all vehicles
VehicleList::Node* VehicleList::head() const{
    return headNode;
}

// This returns the total number of vehicles
int VehicleList::size() const{
    return count;
}

// This returns true if the vehicle list is empty
bool VehicleList::isEmpty() const{
    return count == 0;
}

// This prints all vehicles with their location, capabilities, and current state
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
        curr = curr->next; // It moves to the next vehicle
    }
}
