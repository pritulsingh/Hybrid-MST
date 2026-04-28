#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <cstdlib>
#include <chrono>
using namespace std;

#include "graph.cpp"
#include "dsu.cpp"
#include "mst.cpp"
#include "genetic.cpp"

Graph loadGraph(string filename) {
    ifstream file(filename);
    string line;
    int u, v, w;
    int maxNode = 0;

    vector<Edge> edges;

    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        stringstream ss(line);

        if (ss >> u >> v >> w) {
        } else {
            ss.clear();
            ss.str(line);
            ss >> u >> v;

            w = rand() % 100 + 1; 
        }

        edges.push_back({u, v, w});
        maxNode = max(maxNode, max(u, v));
    }

    Graph g(maxNode + 1);

    for (auto &e : edges)
        g.addEdge(e.u, e.v, e.w);

    return g;
}

int main() {
    Graph g = loadGraph("datasets/tc.txt");
    cout << "----- ORIGINAL GRAPH -----\n";
    cout << "Total Nodes: " << g.V << endl;
    cout << "Total Edges: " << g.edges.size() << endl;

    auto t1 = chrono::high_resolution_clock::now();
    auto mst1 = kruskal(g);
    auto t2 = chrono::high_resolution_clock::now();

    auto mst2 = genetic(g,20,50);
    auto t3 = chrono::high_resolution_clock::now();

    int c1 = 0, c2 = 0;
    for (auto &e : mst1) c1 += e.w;
    for (auto &e : mst2) c2 += e.w;

    cout << "\n----- MST RESULT -----\n";
    cout << "Nodes in MST: " << g.V << endl;
    cout << "Edges in MST: " << mst1.size() << endl;

    cout << "Kruskal MST Cost: " << c1 << endl;
    cout << "Hybrid MST Cost: " << c2 << endl;

    double t_kruskal = chrono::duration<double>(t2 - t1).count();
    double t_genetic = chrono::duration<double>(t3 - t2).count();

    cout << "Kruskal Time: " << t_kruskal << " sec" << endl;
    cout << "Genetic Time: " << t_genetic << " sec" << endl;

    if (mst1.size() == g.V - 1)
        cout << "MST is VALID (Edges = V-1)" << endl;
    else
        cout << "Graph is DISCONNECTED | MSF generated" << endl;

    return 0;
}