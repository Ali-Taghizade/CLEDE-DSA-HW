#ifndef AUDITLOG
#define AUDITLOG

#include <ostream>
#include <string>
#include <types.hpp>

// This class implements an append-only chronological log using a doubly linked list
class AuditLog{
    public:

    // Each node holds one event and pointers to its neighbors
    struct Node{
        LogEntry data;        // This stores the event number and message
        Node* prev = nullptr; // This points to the previous log node
        Node* next = nullptr; // This points to the next log node

        Node(const LogEntry& entry) : data(entry){} // This constructs a node with the given event
    };

    private:

    Node* head = nullptr; // This points to the oldest log entry
    Node* tail = nullptr; // This points to the newest log entry so appending takes O(1) time
    int count = 0;        // This tracks the total number of logged events

    public:

    AuditLog() = default;
    ~AuditLog(); // This destructor frees all nodes when AuditLog is destroyed

    // Copying is disabled so two objects never share and double-free the same pointers
    AuditLog(const AuditLog&) = delete;
    AuditLog& operator=(const AuditLog&) = delete;

    void append(int eventNumber, const std::string& description); // This adds a new event at the tail
    int size() const;                                             // This returns the total log count
    bool isEmpty() const;                                         // This returns true if no entries exist
    void print(std::ostream& os) const;                           // This prints all entries from head to tail
};

#endif
