#ifndef AUDITLOG
#define AUDITLOG

#include <ostream>
#include <string>
#include <types.hpp>

// Append-only chronological log backed by a doubly linked list
class AuditLog{
    public:

    // List node holding one log entry and links to neighbors
    struct Node{
        LogEntry data;
        Node* prev = nullptr;
        Node* next = nullptr;

        Node(const LogEntry& entry) : data(entry){}
    };

    private:

    Node* head = nullptr;
    Node* tail = nullptr;
    int count = 0;

    public:

    AuditLog() = default;
    // Frees all allocated nodes when the log is destroyed
    ~AuditLog();

    // Prevent copying so two objects never share and double-free the same pointers
    AuditLog(const AuditLog&) = delete;
    AuditLog& operator=(const AuditLog&) = delete;

    // Adds a new event to the tail without modifying earlier entries
    void append(int eventNumber, const std::string& description);
    int size() const;
    bool isEmpty() const;
    // Prints all entries from head to tail in chronological order
    void print(std::ostream& os) const;
};

#endif
