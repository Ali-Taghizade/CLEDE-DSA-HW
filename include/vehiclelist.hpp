#ifndef VEHICLELIST
#define VEHICLELIST

#include <ostream>
#include <string>
#include <types.hpp>

// Doubly linked list managing the campus vehicle roster
class VehicleList{
    public:

    // Single list node holding one vehicle and links to neighbors
    struct Node{
        Vehicle data;         // Vehicle record
        Node* prev = nullptr; // Pointer to the previous vehicle node
        Node* next = nullptr; // Pointer to the next vehicle node

        Node(const Vehicle& v) : data(v){} // Construct node with vehicle data
    };

    private:

    Node* headNode = nullptr; // Points to the first vehicle in the list
    Node* tailNode = nullptr; // Points to the last vehicle in the list
    int count = 0;            // Total number of registered vehicles

    Node* findNode(const std::string& id) const; // Internal helper to locate a node by vehicle ID

    public:

    VehicleList() = default;
    ~VehicleList(); // Frees all vehicle nodes on destruction

    // Disable copying to prevent shallow-copied pointers and double-free errors
    VehicleList(const VehicleList&) = delete;
    VehicleList& operator=(const VehicleList&) = delete;

    bool insert(const Vehicle& v);                                                       // Append vehicle if ID is unique
    Vehicle* find(const std::string& id);                                                // Return mutable pointer or nullptr
    const Vehicle* find(const std::string& id) const;                                    // Return read-only pointer or nullptr
    bool updateStatus(const std::string& id, VehicleState state, const std::string& assignedReqId); // Set state and assigned request
    bool updateLocation(const std::string& id, const std::string& vertex);               // Update current vertex after trip
    bool remove(const std::string& id);                                                  // Unlink and delete vehicle by ID

    Node* head() const;                 // Expose headNode so dispatcher can scan all vehicles
    int size() const;                   // Return number of vehicles
    bool isEmpty() const;               // Return true if list has no vehicles
    void printAll(std::ostream& os) const; // Print every vehicle in insertion order
};

#endif
