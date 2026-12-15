#ifndef REQUESTSTORE
#define REQUESTSTORE

#include <ostream>
#include <string>
#include <types.hpp>

// Central doubly linked list storing all requests in arrival order.
// Requests are never deleted here; their state transitions in place.
class RequestStore{
    public:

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

    Node* findNode(const std::string& id) const;

    public:

    RequestStore() = default;
    ~RequestStore();

    // Disable copying to prevent double-free of dynamically allocated nodes
    RequestStore(const RequestStore&) = delete;
    RequestStore& operator=(const RequestStore&) = delete;

    bool insert(const Request& req);
    Request* find(const std::string& id);
    const Request* find(const std::string& id) const;

    int size() const;
    bool isEmpty() const;
    void printAll(std::ostream& os) const;
};

#endif
