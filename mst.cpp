#include <algorithm>
using namespace std;

bool cmp(Edge a, Edge b) {
    return a.w < b.w;
}

vector<Edge> kruskal(Graph &g) {
    vector<Edge> result;

    sort(g.edges.begin(), g.edges.end(), cmp);
    DSU dsu(g.V);

    for (auto &e : g.edges) {
        if (dsu.find(e.u) != dsu.find(e.v)) {
            result.push_back(e);
            dsu.unite(e.u, e.v);
        }
    }

    return result;
}