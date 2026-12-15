#include <graph.hpp>
#include <limits>
#include <utility>
using namespace std;

struct MinHeapItem{
    int dist;
    int vertexIdx;
};

// Custom binary min-heap used by Dijkstra's shortest-path algorithm
class DijkstraMinHeap{
    private:

    vector<MinHeapItem> data;

    static bool lessThan(const MinHeapItem& a, const MinHeapItem& b){
        if(a.dist != b.dist) return a.dist < b.dist;
        return a.vertexIdx < b.vertexIdx;
    }

    void siftUp(int idx){
        while(idx > 0){
            int parent = (idx - 1) / 2;
            if(lessThan(data[idx], data[parent])){
                swap(data[idx], data[parent]);
                idx = parent;
            }
            else break;
        }
    }

    void siftDown(int idx){
        int n = (int)data.size();
        while(true){
            int left = 2 * idx + 1;
            int right = 2 * idx + 2;
            int best = idx;

            if(left < n && lessThan(data[left], data[best])) best = left;
            if(right < n && lessThan(data[right], data[best])) best = right;

            if(best != idx){
                swap(data[idx], data[best]);
                idx = best;
            }
            else break;
        }
    }

    public:

    void push(int dist, int vertexIdx){
        data.push_back(MinHeapItem{dist, vertexIdx});
        siftUp((int)data.size() - 1);
    }

    bool pop(MinHeapItem& out){
        if(data.empty()) return false;
        out = data[0];
        if(data.size() > 1){
            data[0] = data.back();
            data.pop_back();
            siftDown(0);
        }
        else{
            data.pop_back();
        }
        return true;
    }

    bool isEmpty() const{
        return data.empty();
    }
};

// Frees all adjacency-list EdgeNodes for every vertex
CampusGraph::~CampusGraph(){
    for(int i = 0; i < (int)vertices.size(); i++){
        EdgeNode* curr = vertices[i].head;
        while(curr != nullptr){
            EdgeNode* next = curr->next;
            delete curr;
            curr = next;
        }
    }
}

int CampusGraph::findVertexIndex(const string& id) const{
    for(int i = 0; i < (int)vertices.size(); i++){
        if(vertices[i].id == id) return i;
    }
    return -1;
}

bool CampusGraph::hasVertex(const string& id) const{
    return findVertexIndex(id) != -1;
}

int CampusGraph::vertexCount() const{
    return (int)vertices.size();
}

bool CampusGraph::hasEdge(int uIdx, int vIdx) const{
    const EdgeNode* curr = vertices[uIdx].head;
    while(curr != nullptr){
        if(curr->to == vIdx) return true;
        curr = curr->next;
    }
    return false;
}

bool CampusGraph::addVertex(const string& id, string& errOut){
    if(id.empty()){
        errOut = "Vertex ID cannot be empty.";
        return false;
    }
    if(hasVertex(id)){
        errOut = "Duplicate vertex ID: " + id;
        return false;
    }
    Vertex v;
    v.id = id;
    v.head = nullptr;
    vertices.push_back(v);
    return true;
}

// Adds an undirected road by inserting two directed EdgeNodes (u->v and v->u)
bool CampusGraph::addRoad(const string& u, const string& v, int weight, string& errOut){
    if(weight < 0){
        errOut = "Road weight cannot be negative.";
        return false;
    }
    if(u == v){
        errOut = "Self-loop roads are not allowed: " + u;
        return false;
    }
    int uIdx = findVertexIndex(u);
    if(uIdx == -1){
        errOut = "Unknown vertex: " + u;
        return false;
    }
    int vIdx = findVertexIndex(v);
    if(vIdx == -1){
        errOut = "Unknown vertex: " + v;
        return false;
    }
    if(hasEdge(uIdx, vIdx)){
        errOut = "Duplicate road between " + u + " and " + v;
        return false;
    }

    vertices[uIdx].head = new EdgeNode(vIdx, weight, vertices[uIdx].head);
    vertices[vIdx].head = new EdgeNode(uIdx, weight, vertices[vIdx].head);
    return true;
}

// Computes shortest path and cost from 'from' to 'to' using Dijkstra's algorithm
RouteResult CampusGraph::shortestPath(const string& from, const string& to) const{
    RouteResult result;
    int src = findVertexIndex(from);
    int dst = findVertexIndex(to);
    if(src == -1 || dst == -1) return result;

    if(src == dst){
        result.reachable = true;
        result.totalCost = 0;
        result.path.push_back(vertices[src].id);
        return result;
    }

    int n = (int)vertices.size();
    const int INF = numeric_limits<int>::max();

    vector<int> dist(n, INF);
    vector<int> parent(n, -1);
    vector<bool> visited(n, false);

    dist[src] = 0;
    DijkstraMinHeap pq;
    pq.push(0, src);

    MinHeapItem current{};
    while(pq.pop(current)){
        int u = current.vertexIdx;
        if(visited[u]) continue;
        visited[u] = true;

        if(u == dst) break;

        const EdgeNode* edge = vertices[u].head;
        while(edge != nullptr){
            int v = edge->to;
            if(!visited[v] && dist[u] <= INF - edge->weight){
                int newDist = dist[u] + edge->weight;
                if(newDist < dist[v]){
                    dist[v] = newDist;
                    parent[v] = u;
                    pq.push(newDist, v);
                }
            }
            edge = edge->next;
        }
    }

    if(dist[dst] == INF) return result;

    // Reconstruct shortest path backward from dst to src via parent pointers, then reverse
    vector<string> revPath;
    for(int curr = dst; curr != -1; curr = parent[curr]){
        revPath.push_back(vertices[curr].id);
    }

    result.reachable = true;
    result.totalCost = dist[dst];
    result.path.reserve(revPath.size());
    for(int i = (int)revPath.size() - 1; i >= 0; i--){
        result.path.push_back(revPath[i]);
    }
    return result;
}
