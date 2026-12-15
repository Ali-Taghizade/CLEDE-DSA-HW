#ifndef REQUESTSTORE
#define REQUESTSTORE

#include <ostream>
#include <string>
#include <types.hpp>

// Central doubly linked list holding all requests in arrival order
class RequestStore{
    public:

    // List node storing the full request record
    struct Node{
        Request data;
        Node* prev = nullptr;
        Node* next = nullptr;

        Node(const Request& r) : data(r){}
    };

    private:

    Node* headNode = nullptr;
    Node* tailNode = nullptr;
    int count = 0;

    // Internal helper to find a request node by ID
    Node* findNode(const std::string& id) const;

    public:

    RequestStore() = default;
    // Frees all request nodes on destruction
    ~RequestStore();

    // Disallow copying to prevent double-free of dynamic nodes
    RequestStore(const RequestStore&) = delete;
    RequestStore& operator=(const RequestStore&) = delete;

    // Appends a request to the tail if its ID is unique
    bool insert(const Request& req);
    // Returns a mutable pointer so the dispatcher can update request state
    Request* find(const std::string& id);
    const Request* find(const std::string& id) const;

    int size() const;
    bool isEmpty() const;
    void printAll(std::ostream& os) const;
};

#endif
