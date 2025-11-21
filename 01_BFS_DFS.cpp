#include <iostream>
#include <vector>
#include <queue>
#include <stack>
using namespace std;

class graph
{
    int v;
    vector<vector<int>> adj;

    public:
        graph(int vertices) 
        {
            v = vertices;
            adj.resize(v);
        }

    void add_edge()
    {
        while(1)
        {
            int u,v;
            cout << "Add edge : ";
            cin >> u >> v ; 

            if(u == 99)
                break;

            adj[u].push_back(v);
        }
    }

    void list()
    {
        for (int i = 0; i < adj.size(); i++)
        {
            cout << i << " -> ";
            for (int y : adj[i])
                cout << y << " -> ";
            cout << endl;
        }
    }

    void BFS()
    {
        int start; 
        cout << "\n BFS start from : " ;
        cin >> start;

        vector<int> order;

        //initialize all nodes to state 1
        vector<bool> visited(v,false);
        queue<int> Q;

        //pushing node
        visited[start] = true;
        Q.push(start);

        cout << "\n  Starting BFS from node : " << start ;

        while(!Q.empty())
        {
            int curr = Q.front(); Q.pop();
            order.push_back(curr);

            cout << "\n       " << "Processing node : " << curr  << "  Pushing nodes : " ;

            for(int neighbour : adj[curr])
            {
                if(!visited[neighbour])
                {
                    visited[neighbour] = true;
                    Q.push(neighbour);
                    cout << neighbour << " ";
                }
            }
        }

        cout << "\n" << "\n" << "  BFS ORDER : ";
        for(int x : order) 
            cout << x << " -> ";

    }
    
    void DFS()
    {
        int start; 
        cout << "\n\n DFS start from : " ;
        cin >> start;

        vector<int> order;

        //initialize all nodes to state 1
        vector<bool> visited(v,false);
        stack<int> S;

        //pushing node
        visited[start] = true;
        S.push(start);

        cout << "\n  Starting DFS from node : " << start ;

        while(!S.empty())
        {
            int curr = S.top(); S.pop();
            order.push_back(curr);

            cout << "\n       " << "Processing node : " << curr  << "  Pushing nodes : " ;

            for(int neighbour : adj[curr])
            {
                if(!visited[neighbour])
                {
                    visited[neighbour] = true;
                    S.push(neighbour);
                    cout << neighbour << " ";
                }
            }
        }

        cout << "\n" << "\n" << "  DFS ORDER : ";
        for(int x : order) 
            cout << x << " -> ";
    }
};

int main()
{
    vector<int> BFS_order;

    int n;
    cout << "Enter no of vertices : ";
    cin >> n;

    graph G(n) ;
    G.add_edge();
    G.list();
    G.BFS();
    G.DFS();

    return 0;
}