#include <auditlog.hpp>
using namespace std;

// Destructor walks from head to tail and frees every node
AuditLog::~AuditLog(){
    Node* curr = head;           // Start at the first node
    while(curr != nullptr){      // Loop until we pass the end of the list
        Node* next = curr->next; // Save the next address before deleting curr
        delete curr;             // Free the current node from heap memory
        curr = next;             // Move forward to the saved next node
    }
}

// Append a new log entry to the tail in constant time
void AuditLog::append(int eventNumber, const string& description){
    LogEntry entry{eventNumber, description}; // Build the LogEntry payload
    Node* node = new Node(entry);             // Allocate a new node on the heap
    if(tail == nullptr){
        head = tail = node; // Empty list case: new node is both head and tail
    }
    else{
        tail->next = node; // Point current tail forward to the new node
        node->prev = tail; // Point new node backward to the current tail
        tail = node;       // Update tail to be the new node
    }
    count++; // Increment total logged event count
}

// Return total number of log entries
int AuditLog::size() const{
    return count;
}

// Return true when the log has no entries
bool AuditLog::isEmpty() const{
    return count == 0;
}

// Print every log entry from head to tail in chronological order
void AuditLog::print(ostream& os) const{
    if(head == nullptr){
        os << "Audit log is empty.\n"; // Handle empty log case
        return;
    }
    const Node* curr = head; // Start reading from the oldest entry
    while(curr != nullptr){
        os << "[Event " << curr->data.eventNumber << "] " << curr->data.description << "\n";
        curr = curr->next; // Advance to the next entry
    }
}
