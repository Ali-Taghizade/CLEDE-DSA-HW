#include <vehiclelist.hpp>
using namespace std;

VehicleList::~VehicleList(){
    Node* curr = headNode;
    while(curr != nullptr){
        Node* next = curr->next;
        delete curr;
        curr = next;
    }
}

VehicleList::Node* VehicleList::findNode(const string& id) const{
    Node* curr = headNode;
    while(curr != nullptr){
        if(curr->data.id == id) return curr;
        curr = curr->next;
    }
    return nullptr;
}

bool VehicleList::insert(const Vehicle& v){
    if(findNode(v.id) != nullptr) return false;
    Node* node = new Node(v);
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

Vehicle* VehicleList::find(const string& id){
    Node* node = findNode(id);
    return (node != nullptr) ? &node->data : nullptr;
}

const Vehicle* VehicleList::find(const string& id) const{
    const Node* node = findNode(id);
    return (node != nullptr) ? &node->data : nullptr;
}

bool VehicleList::updateStatus(const string& id, VehicleState state, const string& assignedReqId){
    Node* node = findNode(id);
    if(node == nullptr) return false;
    node->data.state = state;
    node->data.assignedRequestId = assignedReqId;
    return true;
}

bool VehicleList::updateLocation(const string& id, const string& vertex){
    Node* node = findNode(id);
    if(node == nullptr) return false;
    node->data.currentVertex = vertex;
    return true;
}

bool VehicleList::remove(const string& id){
    Node* node = findNode(id);
    if(node == nullptr) return false;

    if(node->prev != nullptr) node->prev->next = node->next;
    else headNode = node->next;

    if(node->next != nullptr) node->next->prev = node->prev;
    else tailNode = node->prev;

    delete node;
    count--;
    return true;
}

VehicleList::Node* VehicleList::head() const{
    return headNode;
}

int VehicleList::size() const{
    return count;
}

bool VehicleList::isEmpty() const{
    return count == 0;
}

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
        curr = curr->next;
    }
}
