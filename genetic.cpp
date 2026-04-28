#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>

using namespace std;

// helper
int cost(vector<Edge> &tree) {
    int sum = 0;
    for (auto &e : tree) sum += e.w;
    return sum;
}

// repair → make valid MST
vector<Edge> repair(Graph &g, vector<Edge> &edges) {
    DSU dsu(g.V);
    vector<Edge> tree;

    for (auto &e : edges) {
        if (dsu.find(e.u) != dsu.find(e.v)) {
            tree.push_back(e);
            dsu.unite(e.u, e.v);
        }
    }

    for (auto &e : g.edges) {
        if (tree.size() == g.V - 1) break;
        if (dsu.find(e.u) != dsu.find(e.v)) {
            tree.push_back(e);
            dsu.unite(e.u, e.v);
        }
    }

    return tree;
}

// crossover
vector<Edge> crossover(vector<Edge> &p1, vector<Edge> &p2, Graph &g) {
    vector<Edge> child;

    for (int i = 0; i < p1.size(); i++) {
        if (rand() % 2)
            child.push_back(p1[i]);
        else
            child.push_back(p2[i]);
    }

    return repair(g, child);
}

// mutation
void mutate(vector<Edge> &tree, Graph &g) {
    int idx = rand() % tree.size();
    tree[idx] = g.edges[rand() % g.edges.size()];
}

// MAIN GA
vector<Edge> genetic(Graph &g,int POP,int GEN) {
    srand(time(0));

    // POP  keeep 20 different solutions
    // GEN  no. of times we improves

    vector<vector<Edge>> population;

    // initial population (start from Kruskal)
        
    vector<Edge> base = kruskal(g);

    for (int i = 0; i < POP; i++) {
        vector<Edge> temp = base;
        mutate(temp, g);
        temp = repair(g, temp);
        population.push_back(temp);
    }

    // evolution
    for (int gen = 0; gen < GEN; gen++) {

        // sort by fitness
        sort(population.begin(), population.end(),
             [](vector<Edge> &a, vector<Edge> &b) {
                 return cost(a) < cost(b);
             });

        // keep best half
        population.resize(POP / 2);

        // generate new children
        while (population.size() < POP) {
            //randomply pick 2 trees (i) and (j) from the best half section of trees
            int i = rand() % (POP / 2);
            int j = rand() % (POP / 2);

            //union/ overlapped graph of the two (i) and (j)
            vector<Edge> child = crossover(population[i], population[j], g);

            //only 30% times use random replacement of an edge
            if (rand() % 100 < 30)
                mutate(child, g);

            //final repair if duplicate edges or missing nodes(forest)
            child = repair(g, child);
            //store the repaired(valid) result 
            population.push_back(child);
        }
    }

    // return best
    return *min_element(population.begin(), population.end(),
        [](vector<Edge> &a, vector<Edge> &b) {
            return cost(a) < cost(b);
        });
}