#ifndef AUDITLOG
#define AUDITLOG

#include <ostream>
#include <string>
#include <types.hpp>

// Append-only chronological audit log implemented as a custom doubly linked list
class AuditLog{
    public:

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
    ~AuditLog();

    // Disable copying to prevent shallow-copied pointers and double-free errors
    AuditLog(const AuditLog&) = delete;
    AuditLog& operator=(const AuditLog&) = delete;

    // Appends a new event to the tail in O(1) time
    void append(int eventNumber, const std::string& description);
    int size() const;
    bool isEmpty() const;
    void print(std::ostream& os) const;
};

#endif
