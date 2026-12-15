#include <auditlog.hpp>
using namespace std;

// The destructor walks from head to tail and frees every node
AuditLog::~AuditLog(){
    Node* curr = head;           // It starts at the first node
    while(curr != nullptr){      // The loop runs until curr passes the end of the list
        Node* next = curr->next; // This saves the next address before deleting curr
        delete curr;             // This frees the current node from heap memory
        curr = next;             // It moves forward to the saved next node
    }
}

// This method appends a new log entry to the tail in constant time
void AuditLog::append(int eventNumber, const string& description){
    LogEntry entry{eventNumber, description}; // This builds the LogEntry payload
    Node* node = new Node(entry);             // This allocates a new node on the heap
    if(tail == nullptr){
        head = tail = node; // When the list is empty, the new node becomes both head and tail
    }
    else{
        tail->next = node; // The current tail points forward to the new node
        node->prev = tail; // The new node points backward to the current tail
        tail = node;       // The tail pointer moves to the new node
    }
    count++; // This increments the total logged event count
}

// This returns the total number of log entries
int AuditLog::size() const{
    return count;
}

// This returns true when the log has no entries
bool AuditLog::isEmpty() const{
    return count == 0;
}

// This prints every log entry from head to tail in chronological order
void AuditLog::print(ostream& os) const{
    if(head == nullptr){
        os << "Audit log is empty.\n"; // This handles the empty log case
        return;
    }
    const Node* curr = head; // It starts reading from the oldest entry
    while(curr != nullptr){
        os << "[Event " << curr->data.eventNumber << "] " << curr->data.description << "\n";
        curr = curr->next; // This advances to the next entry
    }
}
