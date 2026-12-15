#ifndef PACKAGEBST
#define PACKAGEBST

#include <ostream>
#include <string>
#include <types.hpp>

// Binary Search Tree (keyed by package ID) for storing and querying campus packages
class PackageBST{
    private:

    struct Node{
        Package data;
        Node* left = nullptr;
        Node* right = nullptr;

        Node(const Package& pkg) : data(pkg){}
    };

    Node* root = nullptr;
    int count = 0;

    void destroy(Node* node);
    Node* findMin(Node* node) const;
    Node* removeNode(Node* node, const std::string& id, bool& removed);
    void printInOrder(const Node* node, std::ostream& os) const;

    public:

    PackageBST() = default;
    ~PackageBST();

    // Disable copying to prevent double-free of tree nodes
    PackageBST(const PackageBST&) = delete;
    PackageBST& operator=(const PackageBST&) = delete;

    bool insert(const Package& pkg);
    Package* find(const std::string& id);
    const Package* find(const std::string& id) const;
    bool remove(const std::string& id);

    int size() const;
    bool isEmpty() const;
    void printInOrder(std::ostream& os) const;
};

#endif
