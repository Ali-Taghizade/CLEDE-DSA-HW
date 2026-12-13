#include <auditlog.hpp>
using namespace std;

AuditLog::~AuditLog(){
    Node* curr = head;
    while(curr != nullptr){
        Node* next = curr->next;
        delete curr;
        curr = next;
    }
}

void AuditLog::append(int eventNumber, const string& description){
    LogEntry entry{eventNumber, description};
    Node* node = new Node(entry);
    if(tail == nullptr){
        head = tail = node;
    }
    else{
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
