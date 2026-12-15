#ifndef REQUESTSTORE
#define REQUESTSTORE

#include <ostream>
#include <string>
#include <types.hpp>

// This class is a central doubly linked list storing all requests in arrival order
class RequestStore{
    public:

    // Each node holds the full request record
    struct Node{
        Request data;         // This stores the full request data
        Node* prev = nullptr; // This points to the previous request node
        Node* next = nullptr; // This points to the next request node

        Node(const Request& r) : data(r){} // This constructs a node with the request data
    };

    private:

    Node* headNode = nullptr; // This points to the earliest submitted request
    Node* tailNode = nullptr; // This points to the latest submitted request
    int count = 0;            // This tracks the total number of stored requests

    Node* findNode(const std::string& id) const; // This internal helper locates a request node by ID

    public:

    RequestStore() = default;
    ~RequestStore(); // This destructor frees all request nodes on destruction

    // Copying is disabled to prevent double-free of dynamic nodes
    RequestStore(const RequestStore&) = delete;
    RequestStore& operator=(const RequestStore&) = delete;

    bool insert(const Request& req);                  // This appends a request if its ID is unique
    Request* find(const std::string& id);             // This returns a mutable pointer to update state
    const Request* find(const std::string& id) const; // This returns a read-only pointer

    int size() const;                      // This returns the total request count
    bool isEmpty() const;                  // This returns true if no requests exist
    void printAll(std::ostream& os) const; // This prints all requests in arrival order
};

#endif
