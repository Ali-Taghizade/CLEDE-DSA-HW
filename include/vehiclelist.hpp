#ifndef VEHICLELIST
#define VEHICLELIST

#include <ostream>
#include <string>
#include <types.hpp>

// Doubly linked list that manages all campus vehicles
class VehicleList{
    public:

    // List node storing one vehicle and links to adjacent nodes
    struct Node{
        Vehicle data;
        Node* prev = nullptr;
        Node* next = nullptr;

        Node(const Vehicle& v) : data(v){}
    };

    private:

    Node* headNode = nullptr;
    Node* tailNode = nullptr;
    int count = 0;

    // Internal helper to locate a node by vehicle ID
    Node* findNode(const std::string& id) const;

    public:

    VehicleList() = default;
    // Cleans up all vehicle nodes on destruction
    ~VehicleList();

    // Disallow copying to avoid shallow-copied pointers and double-free bugs
    VehicleList(const VehicleList&) = delete;
    VehicleList& operator=(const VehicleList&) = delete;

    // Appends a vehicle if its ID is not already present
    bool insert(const Vehicle& v);
    // Returns a mutable pointer to the vehicle, or nullptr if not found
    Vehicle* find(const std::string& id);
    // Returns a read-only pointer to the vehicle, or nullptr if not found
    const Vehicle* find(const std::string& id) const;
    bool updateStatus(const std::string& id, VehicleState state, const std::string& assignedReqId);
    bool updateLocation(const std::string& id, const std::string& vertex);
    // Unlinks and deletes a vehicle node by ID
    bool remove(const std::string& id);

    // Exposes the head node so the dispatcher can scan eligible vehicles
    Node* head() const;
    int size() const;
    bool isEmpty() const;
    void printAll(std::ostream& os) const;
};

#endif
