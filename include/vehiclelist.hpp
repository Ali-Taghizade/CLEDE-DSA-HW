#ifndef VEHICLELIST
#define VEHICLELIST

#include <ostream>
#include <string>
#include <types.hpp>

// This class manages the campus vehicle roster using a doubly linked list
class VehicleList{
    public:

    // Each node holds one vehicle and pointers to adjacent nodes
    struct Node{
        Vehicle data;         // This stores the vehicle record
        Node* prev = nullptr; // This points to the previous vehicle node
        Node* next = nullptr; // This points to the next vehicle node

        Node(const Vehicle& v) : data(v){} // This constructs a node with the given vehicle
    };

    private:

    Node* headNode = nullptr; // This points to the first vehicle in the list
    Node* tailNode = nullptr; // This points to the last vehicle in the list
    int count = 0;            // This tracks the total number of registered vehicles

    Node* findNode(const std::string& id) const; // This internal helper locates a node by vehicle ID

    public:

    VehicleList() = default;
    ~VehicleList(); // This destructor frees all vehicle nodes on destruction

    // Copying is disabled to prevent shallow-copied pointers and double-free errors
    VehicleList(const VehicleList&) = delete;
    VehicleList& operator=(const VehicleList&) = delete;

    bool insert(const Vehicle& v);                                                       // This appends a vehicle if its ID is unique
    Vehicle* find(const std::string& id);                                                // This returns a mutable pointer or nullptr
    const Vehicle* find(const std::string& id) const;                                    // This returns a read-only pointer or nullptr
    bool updateStatus(const std::string& id, VehicleState state, const std::string& assignedReqId); // This updates state and assigned request
    bool updateLocation(const std::string& id, const std::string& vertex);               // This updates the current vertex after a trip
    bool remove(const std::string& id);                                                  // This unlinks and deletes a vehicle by ID

    Node* head() const;                    // This exposes headNode so the dispatcher can scan all vehicles
    int size() const;                      // This returns the number of vehicles
    bool isEmpty() const;                  // This returns true if the list has no vehicles
    void printAll(std::ostream& os) const; // This prints every vehicle in insertion order
};

#endif
