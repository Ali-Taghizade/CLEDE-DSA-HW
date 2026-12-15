#include <auditlog.hpp>
using namespace std;

// Walk from head to tail and free every node; save next before deleting curr
AuditLog::~AuditLog(){
    Node* curr = head;
    while(curr != nullptr){
        Node* next = curr->next;
        delete curr;
        curr = next;
    }
}

// Append a new event to the tail in constant time
void AuditLog::append(int eventNumber, const string& description){
    LogEntry entry{eventNumber, description};
    Node* node = new Node(entry);
    if(tail == nullptr){
        // First entry becomes both head and tail
        head = tail = node;
    }
    else{
        // Link new node after the current tail and advance tail
        tail->next = node;
        node->prev = tail;
        tail = node;
    }
    count++;
}

int AuditLog::size() const{
    return count;
}

bool AuditLog::isEmpty() const{
    return count == 0;
}

// Print every log entry from oldest to newest
void AuditLog::print(ostream& os) const{
    if(head == nullptr){
        os << "Audit log is empty.\n";
        return;
    }
    const Node* curr = head;
    while(curr != nullptr){
        os << "[Event " << curr->data.eventNumber << "] " << curr->data.description << "\n";
        curr = curr->next;
    }
}
