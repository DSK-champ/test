#include <iostream>
#include <vector>
#include <queue>
#include <iomanip>
using namespace std;

struct Edge {
    int v, w;
};

class Graph {
public:
    int n;
    vector<vector<Edge>> adj;
    vector<vector<int>> matrix;

    Graph(int n) : n(n) {
        adj.resize(n);
        matrix = vector<vector<int>>(n, vector<int>(n, 0));
    }

    void addEdge(int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});

        matrix[u][v] = w;
        matrix[v][u] = w;
    }

    void printGraph() {
        cout << "\n===== ADJACENCY LIST =====\n";
        for (int i = 0; i < n; i++) {
            cout << i << " -> ";
            for (auto &e : adj[i])
                cout << "(" << e.v << "," << e.w << ") ";
            cout << "\n";
        }

        cout << "\n===== ADJACENCY MATRIX =====\n";
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++)
                cout << setw(2) << setfill(' ') << matrix[i][j] << " ";
            cout << "\n";
        }
    }

    void print_array(const string &label, const vector<int> &arr) {
        cout << " " << label << ": [ ";
        for (auto x : arr) {
            if (x == 1e9) cout << "INF ";
            else cout << setw(2) << x << " ";
        }
        cout << "]\n";
    }

    void print_bool_array(const string &label, const vector<bool> &arr) {
        cout << " " << label << ": [ ";
        for (auto x : arr)
            cout << (x ? "T " : "F ");
        cout << "]\n";
    }

    void prim(int start = 0) {
        vector<bool> inMST(n, false);
        vector<int> key(n, 1e9);
        vector<int> parent(n, -1);

        priority_queue<
            pair<int,int>,
            vector<pair<int,int>>,
            greater<pair<int,int>>
        > pq;

        key[start] = 0;
        pq.push({0, start});

        int totalWeight = 0;
        int iteration = 1;

        cout << "\n===== PRIM'S ALGORITHM DEBUG TRACE =====\n";

        while (!pq.empty()) {
            int u = pq.top().second;
            int w = pq.top().first;
            pq.pop();

            if (inMST[u]) continue;

            cout << "\n----------------------------------------\n";
            cout << "Iteration " << iteration++ << "\n";
            cout << "Picked node: " << u << " (key = " << w << ")\n";

            inMST[u] = true;

            if (parent[u] != -1) {
                cout << "Added MST Edge: "
                     << parent[u] << " -- " << u
                     << " (w=" << key[u] << ")\n";
                totalWeight += key[u];
            } else {
                cout << "Start node selected, no edge added\n";
            }

            cout << "\nCurrent arrays:\n";
            print_array("key   ", key);
            print_array("parent", parent);
            print_bool_array("inMST ", inMST);

            cout << "\nChecking neighbors of " << u << "...\n";

            for (auto &edge : adj[u]) {
                int v = edge.v;
                int weight = edge.w;

                cout << "  Edge (" << u << " -> " << v << ") w=" << weight;

                if (!inMST[v] && weight < key[v]) {
                    key[v] = weight;
                    parent[v] = u;
                    pq.push({key[v], v});
                    cout << "   --> UPDATED (key=" << key[v]
                         << ", parent=" << u << ")";
                }
                cout << "\n";
            }

            cout << "\nAfter update:\n";
            print_array("key   ", key);
            print_array("parent", parent);
            print_bool_array("inMST ", inMST);
        }

        cout << "\n===== FINAL MST =====\n";
        for (int v = 0; v < n; v++) {
            if (parent[v] != -1)
                cout << parent[v] << " -- " << v
                     << " (w=" << key[v] << ")\n";
        }
        cout << "\nTotal MST Weight = " << totalWeight << "\n";
    }
};

int main() {
    Graph g(9);

    g.addEdge(0,1,4);
    g.addEdge(0,7,8);
    g.addEdge(1,2,8);
    g.addEdge(1,7,11);
    g.addEdge(2,3,7);
    g.addEdge(2,8,2);
    g.addEdge(2,5,4);
    g.addEdge(3,4,9);
    g.addEdge(3,5,14);
    g.addEdge(4,5,10);
    g.addEdge(5,6,2);
    g.addEdge(6,7,1);
    g.addEdge(6,8,6);
    g.addEdge(7,8,7);

    g.printGraph();   // 👈 prints adjacency list + matrix

    g.prim(0);        // 👈 full debug Prim

    return 0;
}
