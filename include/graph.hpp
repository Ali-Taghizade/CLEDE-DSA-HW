#ifndef GRAPH
#define GRAPH

#include <string>
#include <vector>
#include <types.hpp>

// Static undirected weighted campus graph using custom adjacency linked lists and Dijkstra's algorithm
class CampusGraph{
    private:

    // Adjacency list edge node representing an undirected road segment
    struct EdgeNode{
        int to;
        int weight;
        EdgeNode* next;

        EdgeNode(int dest, int w, EdgeNode* nxt) : to(dest), weight(w), next(nxt){}
    };

    struct Vertex{
        std::string id;
        EdgeNode* head = nullptr;
    };

    std::vector<Vertex> vertices;

    bool hasEdge(int uIdx, int vIdx) const;

    public:

    CampusGraph() = default;
    ~CampusGraph();

    // Disable copying to prevent double-free of adjacency list EdgeNodes
    CampusGraph(const CampusGraph&) = delete;
    CampusGraph& operator=(const CampusGraph&) = delete;

    bool addVertex(const std::string& id, std::string& errOut);
    bool addRoad(const std::string& u, const std::string& v, int weight, std::string& errOut);

    bool hasVertex(const std::string& id) const;
    int findVertexIndex(const std::string& id) const;
    int vertexCount() const;

    // Computes shortest path and total travel cost from 'from' to 'to' using Dijkstra
    RouteResult shortestPath(const std::string& from, const std::string& to) const;
};

#endif
