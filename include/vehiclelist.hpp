#ifndef VEHICLELIST
#define VEHICLELIST

#include <ostream>
#include <string>
#include <types.hpp>

// Doubly linked list managing all campus vehicles and their live states/locations
class VehicleList{
    public:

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

    Node* findNode(const std::string& id) const;

    public:

    VehicleList() = default;
    ~VehicleList();

    // Disable copying because nodes are dynamically allocated
    VehicleList(const VehicleList&) = delete;
    VehicleList& operator=(const VehicleList&) = delete;

    // Inserts a vehicle at the tail if its ID is unique; returns false on duplicate
    bool insert(const Vehicle& v);
    Vehicle* find(const std::string& id);
    const Vehicle* find(const std::string& id) const;
    bool updateStatus(const std::string& id, VehicleState state, const std::string& assignedReqId);
    bool updateLocation(const std::string& id, const std::string& vertex);
    // Unlinks and deletes a vehicle node by ID in O(1) after lookup
    bool remove(const std::string& id);

    Node* head() const;
    int size() const;
    bool isEmpty() const;
    void printAll(std::ostream& os) const;
};

#endif
