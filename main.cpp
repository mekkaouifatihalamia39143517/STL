#include <iostream>
#include <vector>
#include <fstream>
#include <algorithm>
using namespace std;

// Structure to represent an edge
struct Edge {
    int u, v, w;
};

// Disjoint Set Union (Union-Find) structure
struct DSU {
    vector<int> parent, rank;
    DSU(int n) {
        parent.resize(n+1);
        rank.resize(n+1, 0);
        for (int i=0; i<=n; i++) parent[i] = i;
    }
    // Find with path compression
    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }
    // Union by rank
    bool unite(int a, int b) {
        int ra = find(a), rb = find(b);
        if (ra == rb) return false;
        if (rank[ra] < rank[rb]) parent[ra] = rb;
        else if (rank[ra] > rank[rb]) parent[rb] = ra;
        else {
            parent[rb] = ra;
            rank[ra]++;
        }
        return true;
    }
};

// Graph class
class Graph {
private:
    int n; // number of vertices
    vector<Edge> edges; // list of edges

public:
    // Constructor: read graph from file
    Graph(const string& filename) {
        ifstream in(filename);
        if (!in) {
            cerr << "Error: cannot open file\n";
            exit(1);
        }
        in >> n;
        int u, v, w;
        while (in >> u >> v >> w) {
            edges.push_back({u, v, w});
        }
        in.close();
    }

    // Kruskal's algorithm to compute MST
    pair<int, vector<Edge>> kruskalMST() {
        // Sort edges by weight
        sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b){
            return a.w < b.w;
        });

        DSU dsu(n);
        vector<Edge> mst;
        int total = 0;

        // Add edges while avoiding cycles
        for (auto &e : edges) {
            if (dsu.unite(e.u, e.v)) {
                mst.push_back(e);
                total += e.w;
                if ((int)mst.size() == n-1) break; // MST is complete
            }
        }
        return {total, mst};
    }
};

int main() {
    Graph g("graph.txt"); // input file with graph data
    auto result = g.kruskalMST();
    int cost = result.first;
    auto mst = result.second;

    cout << "MST cost: " << cost << "\n";
    cout << "Edges in MST:\n";
    for (auto &e : mst) {
        cout << e.u << " - " << e.v << " (weight " << e.w << ")\n";
    }
    return 0;
}

