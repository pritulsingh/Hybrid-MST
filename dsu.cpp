#include <vector>
using namespace std;

class DSU {
public:
    vector<int> parent, rankv;

    DSU(int n) {
        parent.resize(n);
        rankv.resize(n, 0);

        for (int i = 0; i < n; i++)
            parent[i] = i;
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a != b) {
            if (rankv[a] < rankv[b])
                parent[a] = b;
            else if (rankv[a] > rankv[b])
                parent[b] = a;
            else {
                parent[b] = a;
                rankv[a]++;
            }
        }
    }
};