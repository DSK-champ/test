#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u,v, w;
};

class Graph {
public:
    int n;
    vector<vector<Edge>> adj;
    vector<vector<int>> matrix;
    vector<int> parent;
    vector<int> dist;
    vector<bool> visited;
    vector<Edge> edge_list;

    Graph(int n) : n(n) {
        adj.resize(n);
        matrix = vector<vector<int>>(n, vector<int>(n, 0));

        parent.resize(n);
        for(int i =0 ; i< n ; i++)
            parent[i] = i;

        dist.assign(n,INT_MAX);

        visited.assign(n,false);
    }



    void addEdge(int u, int v, int w) 
    {
        adj[u].push_back({v, w});
        matrix[u][v] = w;

        edge_list.push_back({u,v,w});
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

    void print_stats(int i)
    {
        cout << "\n " << i ;
        cout << " Dist     : ";
        for(auto y : dist)
            cout <<  setw(2) << setfill(' ')  << y << " ";
    }


    void relax(Edge e)
    {
        // cout << "\n     " << e.u << " --(" << setw(2) << setfill(' ') << e.w << ")-- " << e.v ;
        // cout << "\n         dist[" << e.v << "] > dist["<< e.u << "] + " << e.w ;
        // cout << "\n             " << dist[e.v] << " > " << dist[e.u] << " + " << e.w;

        if (dist[e.u] != INT_MAX && dist[e.v] > dist[e.u] + e.w)
        {
            // cout << "         YES" ;
            dist[e.v] = dist[e.u] + e.w;
            parent[e.v] = e.u;
        }
    }


    void Bellman(int src)
    {
        sort(edge_list.begin(), edge_list.end(), [](const Edge &a, const Edge &b) 
        {
            return a.u < b.u;
        });
        for(auto e : edge_list)
            cout << "\n     " << e.u << " --(" << setw(2) << setfill(' ') << e.w << ")-- " << e.v ;

        
        cout << endl;
        cout << endl;

        dist[src] = 0;
        for(int i=0;i<n-1;i++)
        {
            for(auto e : edge_list)
                relax(e);
            print_stats(i+1);
        }
    }
};

int main() {
    Graph g(5);

    // t = 0
    // s = 1
    // x = 2
    // y = 3
    // z = 4

	g.addEdge(0, 2, 5);
    g.addEdge(0, 4, -4);
    g.addEdge(0, 3, 8);
    g.addEdge(1, 0, 6);
    g.addEdge(1, 3, 7);
    g.addEdge(2, 0, -2);
    g.addEdge(3, 2, -3);
    g.addEdge(3, 4, 9);
    g.addEdge(4, 2, 7);
    g.addEdge(4, 1, 2);




    g.printGraph();   

    g.Bellman(0);        

    return 0;
}
