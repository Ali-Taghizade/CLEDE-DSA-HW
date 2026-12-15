#ifndef REQUESTSTORE
#define REQUESTSTORE

#include <ostream>
#include <string>
#include <types.hpp>

// Central doubly linked list storing all requests in arrival order
class RequestStore{
    public:

    // Single list node holding the full request record
    struct Node{
        Request data;         // Full request data
        Node* prev = nullptr; // Pointer to the previous request node
        Node* next = nullptr; // Pointer to the next request node

        Node(const Request& r) : data(r){} // Construct node with request data
    };

    private:

    Node* headNode = nullptr; // Points to the earliest submitted request
    Node* tailNode = nullptr; // Points to the latest submitted request
    int count = 0;            // Total number of stored requests

    Node* findNode(const std::string& id) const; // Internal helper to locate a request node by ID

    public:

    RequestStore() = default;
    ~RequestStore(); // Frees all request nodes on destruction

    // Disable copying to prevent double-free of dynamic nodes
    RequestStore(const RequestStore&) = delete;
    RequestStore& operator=(const RequestStore&) = delete;

    bool insert(const Request& req);                  // Append request if ID is unique
    Request* find(const std::string& id);             // Return mutable pointer to update state
    const Request* find(const std::string& id) const; // Return read-only pointer

    int size() const;                      // Return total request count
    bool isEmpty() const;                  // Return true if no requests exist
    void printAll(std::ostream& os) const; // Print all requests in arrival order
};

#endif
