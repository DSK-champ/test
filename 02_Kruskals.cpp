#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>


using namespace std;

class graph
{
    public:

    struct edge
    {
        int u;
        int v;
        int e;
    };

    
    int v;
    vector<vector<edge>> adj;
    vector<edge> edge_vertices;
    vector<int> parent,rank;
    vector<vector<int>> matrix;
    

    graph(int vertices)
        {
            v = vertices;
            matrix = vector<vector<int>>(v, vector<int>(v, 0));
            adj.resize(v);
            parent.resize(vertices);
            rank.resize(vertices);

            for(int i=0;i<vertices;i++)
            {
                parent[i] = i;            
                rank[i] = 0;
            }

            
        }

    void add_vertices()
    {
        cout << "Enter (u,v,e) type 99,99,99 to stop" << endl;
        int u,v,e;
        while(1) 
        {
            cout << "   ";
            cin >> u >> v >> e;
            if(u == 99 && v == 99 && e == 99)
                break;

            edge_vertices.push_back({u,v,e});
            adj[u].push_back({u,v,e});
            adj[v].push_back({v,u,e});
            matrix[u][v] = e;
            matrix[v][u] = e;
        }
    }

    void print_list()
    {
        for(int i=0; i < adj.size() ; i++)
        {
            cout << "   " << i << " -> ";
            for(auto y : adj[i])
                cout <<  "(" << y.v << "," << y.e << ") -> " ;
            cout << endl;
        }

        cout << " ==> Matrix : " << endl ;
        for(int i=0;i<v ; i++)
        {
            cout << "   " ;
            for(int j=0;j<v;j++)
                cout << setw(2) << setfill(' ') << matrix[i][j] << " ";
            cout << endl;
        }
    }

    int find(int x)
    {
        if(parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }

    bool unite(int a, int b) 
    {
        cout << "\n            Parent [" << a << "] : " << find(a) ; a = find(a); 
        cout << "\n            Parent [" << b << "] : " << find(b) ; b = find(b);

        cout << "\n                 " << a << " == " << b << " : " ;
        if (a == b)
        {
            cout << "YES" ;
            cout << "\nDO NOT UNITE\n";
            return false;
        }

        cout << "NO" ;
        cout << "\n             UNITE" ;
        cout << "\n                     rank[" << a << "] < rank[" << b << "] : " ;

        if (rank[a] < rank[b])
        {
            cout << "YES insert " << a << " in " << b << "'s network";
            swap(a, b);
        }
        else
            cout << "NO insert " << b << " in " << a << "'s network";
        parent[b] = a;

        cout << "\n                    rank[" << a << "] == rank[" << b << "] : ";
        if (rank[a] == rank[b])
        {
            cout << "YES rank[" << a << "]++" ;
            rank[a]++;
        }

        return true;
    }

    void kruskals()
    {
        cout << "Entered Kruskals algorithm \n" << "edges list before sorting : ";
        for(auto dash : edge_vertices)
            cout << dash.e << " ";

        sort(edge_vertices.begin(), edge_vertices.end(),
             [](const edge &a, const edge &b) {
                 return a.e < b.e;
             });

        cout << "\nedges list after sorting : ";
        for(auto dash : edge_vertices)
            cout << dash.e << " ";

        vector<edge> MST;
        int total = 0;

        for (auto &dash : edge_vertices) 
        {
            cout << "\n       Can we unite  " << dash.u << " --" << dash.e << "-- " << dash.v << " : ";
            if (unite(dash.u, dash.v)) 
            {
                cout << "\nWE UNITE EDGE  :  " << dash.u << " --" << dash.e << "-- " << dash.v << endl;
                MST.push_back(dash);
                total += dash.e;
            }

            
        }

        cout << "\nMST Edges:\n";
        for (auto &dash : MST)
            cout << dash.u << " -- " << dash.v << "  (w=" << dash.e << ")\n";

        cout << "\nTotal MST Weight = " << total << "\n";
    }


    
};

int main()
{
    cout << "Gang you want Kruskals? i gotchu gng dw \n" << "Enter the no of nudes you wanna include : " ;
    int n; cin >> n;
    cout << endl;

    graph G(n);
    G.add_vertices();
    G.print_list();
    G.kruskals();

    return 0;
}

/*
0 1 4
0 7 8
1 2 8
1 7 11
2 3 7
2 8 2
2 5 4
3 4 9
3 5 14
4 5 10
5 6 2
6 7 1
6 8 6
7 8 7
*/