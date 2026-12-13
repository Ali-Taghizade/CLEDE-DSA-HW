#ifndef AUDITLOG
#define AUDITLOG

#include <ostream>
#include <string>
#include <types.hpp>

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

    AuditLog(const AuditLog&) = delete;
    AuditLog& operator=(const AuditLog&) = delete;

    void append(int eventNumber, const std::string& description);
    int size() const;
    bool isEmpty() const;
    void print(std::ostream& os) const;
};

#endif
