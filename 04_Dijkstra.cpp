#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int v, w;
};

class Graph {
public:
    int n;
    vector<vector<Edge>> adj;
    vector<vector<int>> matrix;
    vector<int> parent;
    vector<int> dist;
    vector<bool> visited;

    Graph(int n) : n(n) {
        adj.resize(n);
        matrix = vector<vector<int>>(n, vector<int>(n, 0));

        parent.resize(n);
        for(int i =0 ; i< n ; i++)
            parent[i] = i;

        dist.assign(n,INT_MAX);

        visited.assign(n,false);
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

    void print_stats(int i)
    {
        cout << "\nITERRATION NO : " << i ;
        cout << "\nParent   : ";
        for(auto x : parent)
            cout <<  setw(2) << setfill(' ') << x << " ";
        cout << "\nDist     : ";
        for(auto y : dist)
            cout <<  setw(2) << setfill(' ')  << y << " ";
        cout << "\nVisited  : ";
        for(auto z : visited)
            cout <<  setw(2) << setfill(' ') << z << " ";
            

    }

    void printPQ(priority_queue<pair<int,int>,  vector<pair<int,int>>,  greater<pair<int,int>>> pqCopy)
    {
        cout << "\n PQ : [ ";
        while(!pqCopy.empty()) 
        {
            auto p = pqCopy.top();
            cout << "(" << p.first << ", " << p.second << ") ";
            pqCopy.pop();
        }
        cout << "]\n";
    }

    void backtrack(int goal, int source, vector<int> &S)
    {
        if(goal == source)
        {
            S.push_back(goal);
            return;
        }
        S.push_back(goal);
        backtrack(parent[goal],source,S);
    }

    void print_paths()
    {

        cout << "\n";
        for(int i=0 ; i<n ; i++)
        {
            vector<int> S;
            cout << "\n   0" << " --> " << i << " | " << setw(2) << setfill(' ') << dist[i] << " | ";
            backtrack(i,0,S);
            reverse(S.begin(),S.end());
            for(int x : S)
                cout << x << " ";
        }
        cout << "\n";
        cout << "\n";
    }

    int iter = 0;
    void dijkstra(int source)
    {
        priority_queue<pair<int,int>,    vector<pair<int,int>>,    greater<pair<int,int>>> pq;
        dist[source] = 0;

        print_stats(iter); iter++;

        pq.push({0,source});

        while(!pq.empty())
        {
            int u = pq.top().second;
            pq.pop();
            
            if(visited[u]) 
                continue;
            visited[u] = true;

            for(auto e : adj[u])
            {
                cout << "\n         dist[" << e.v << "] > dist["<< u << "] + " << e.w ;
                cout << "\n             " << dist[e.v] << " > " << dist[u] << " + " << e.w;
                if(dist[e.v] > dist[u] + e.w)
                {
                    cout << "         YES" ;
                    dist[e.v] = dist[u] + e.w;
                    parent[e.v] = u;
                    pq.push({dist[e.v],e.v});
                }
                else
                    cout << "         NO";
                
            }
            print_stats(iter); iter++;
            printPQ(pq);
        }

        print_paths();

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

    g.dijkstra(0);        // 👈 full debug Prim

    return 0;
}
