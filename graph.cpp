#include <vector>
using namespace std;

struct Edge {
    int u, v, w;
};

class Graph {
public:
    int V;
    vector<Edge> edges;

    Graph(int n) {
        V = n;
    }

    void addEdge(int u, int v, int w) {
        edges.push_back({u, v, w});
    }
};