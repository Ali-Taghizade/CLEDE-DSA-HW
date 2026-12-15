#ifndef AUDITLOG
#define AUDITLOG

#include <ostream>
#include <string>
#include <types.hpp>

// Append-only chronological log implemented as a doubly linked list
class AuditLog{
    public:

    // Single list node holding one event and links to neighbors
    struct Node{
        LogEntry data;        // Event number and message
        Node* prev = nullptr; // Pointer to the previous log node
        Node* next = nullptr; // Pointer to the next log node

        Node(const LogEntry& entry) : data(entry){} // Construct node with event data
    };

    private:

    Node* head = nullptr; // Points to the oldest log entry
    Node* tail = nullptr; // Points to the newest log entry for O(1) append
    int count = 0;        // Total number of logged events

    public:

    AuditLog() = default;
    ~AuditLog(); // Frees all nodes when AuditLog goes out of scope

    // Disable copying so two instances never share and double-free the same pointers
    AuditLog(const AuditLog&) = delete;
    AuditLog& operator=(const AuditLog&) = delete;

    void append(int eventNumber, const std::string& description); // Add new event at tail
    int size() const;                                             // Return total log count
    bool isEmpty() const;                                         // Return true if no entries exist
    void print(std::ostream& os) const;                           // Print all entries from head to tail
};

#endif
