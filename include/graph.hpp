#ifndef GRAPH
#define GRAPH

#include <string>
#include <vector>
#include <types.hpp>

class CampusGraph{
    private:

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

    CampusGraph(const CampusGraph&) = delete;
    CampusGraph& operator=(const CampusGraph&) = delete;

    bool addVertex(const std::string& id, std::string& errOut);
    bool addRoad(const std::string& u, const std::string& v, int weight, std::string& errOut);

    bool hasVertex(const std::string& id) const;
    int findVertexIndex(const std::string& id) const;
    int vertexCount() const;

    RouteResult shortestPath(const std::string& from, const std::string& to) const;
};

#endif
