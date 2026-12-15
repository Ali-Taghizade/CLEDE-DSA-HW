#include <packagebst.hpp>
using namespace std;

PackageBST::~PackageBST(){
    destroy(root);
}

// Post-order recursive cleanup to free all BST nodes
void PackageBST::destroy(Node* node){
    if(node == nullptr) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

// Iteratively inserts a package by ID; returns false if the ID already exists
bool PackageBST::insert(const Package& pkg){
    if(root == nullptr){
        root = new Node(pkg);
        count++;
        return true;
    }

    Node* curr = root;
    Node* parent = nullptr;
    while(curr != nullptr){
        parent = curr;
        if(pkg.id == curr->data.id) return false;
        else if(pkg.id < curr->data.id) curr = curr->left;
        else curr = curr->right;
    }

    if(pkg.id < parent->data.id) parent->left = new Node(pkg);
    else parent->right = new Node(pkg);
    count++;
    return true;
}

Package* PackageBST::find(const string& id){
    Node* curr = root;
    while(curr != nullptr){
        if(id == curr->data.id) return &curr->data;
        else if(id < curr->data.id) curr = curr->left;
        else curr = curr->right;
    }
    return nullptr;
}

const Package* PackageBST::find(const string& id) const{
    const Node* curr = root;
    while(curr != nullptr){
        if(id == curr->data.id) return &curr->data;
        else if(id < curr->data.id) curr = curr->left;
        else curr = curr->right;
    }
    return nullptr;
}

// Returns the leftmost (minimum ID) node in a subtree, used as in-order successor
PackageBST::Node* PackageBST::findMin(Node* node) const{
    while(node != nullptr && node->left != nullptr){
        node = node->left;
    }
    return node;
}

// Recursively deletes a node by ID, handling 0, 1, and 2-child (in-order successor) cases
PackageBST::Node* PackageBST::removeNode(Node* node, const string& id, bool& removed){
    if(node == nullptr) return nullptr;

    if(id < node->data.id){
        node->left = removeNode(node->left, id, removed);
    }
    else if(id > node->data.id){
        node->right = removeNode(node->right, id, removed);
    }
    else{
        removed = true;
        if(node->left == nullptr && node->right == nullptr){
            delete node;
            return nullptr;
        }
        if(node->left == nullptr){
            Node* temp = node->right;
            delete node;
            return temp;
        }
        if(node->right == nullptr){
            Node* temp = node->left;
            delete node;
            return temp;
        }
        Node* successor = findMin(node->right);
        node->data = successor->data;
        bool dummy = false;
        node->right = removeNode(node->right, successor->data.id, dummy);
    }
    return node;
}

bool PackageBST::remove(const string& id){
    bool removed = false;
    root = removeNode(root, id, removed);
    if(removed) count--;
    return removed;
}

int PackageBST::size() const{
    return count;
}

bool PackageBST::isEmpty() const{
    return count == 0;
}

// In-order traversal prints packages in sorted ascending ID order
void PackageBST::printInOrder(const Node* node, ostream& os) const{
    if(node == nullptr) return;
    printInOrder(node->left, os);
    os << "Package " << node->data.id
       << " | dest=" << node->data.destination
       << " | activeRefs=" << node->data.activeRefCount << "\n";
    printInOrder(node->right, os);
}

void PackageBST::printInOrder(ostream& os) const{
    if(root == nullptr){
        os << "No packages.\n";
        return;
    }
    printInOrder(root, os);
}
