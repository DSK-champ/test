#include <bits/stdc++.h>
using namespace std;

struct task {
    int n;
    int p; 
    int d;  
};

int main()
{
    int n = 7;
    vector<task> T = {
        {1, 40, 4},    {2, 20, 1},    {3, 50, 2},
        {4, 30, 3},    {5, 35, 1},    {6, 45, 2},
        {7, 25, 3}
    };


    sort(T.begin(), T.end(),
        [](const task &a, const task &b){
            return a.p > b.p;   // sort by deadline descending
        }
    );

    cout << "\nPriority wise" << "\n n | p  | d\n";
    for(auto &t : T)
        cout << " " << t.n << " | " << t.p << " | " << t.d << "\n";
    
    int maxD = 0;
    for (auto &t : T)
        maxD = max(maxD, t.d);
    cout << "\n==> Max Deadline : " << maxD;

    vector<int> Final_Task_List(maxD,-1);
    int productivity = 0;
    cout << "\n==> Final Task List : ";
    for(int i=0;i <maxD; i++)
    {
        if(Final_Task_List[i] == -1) cout << "[ ]";
        else cout << "[" << Final_Task_List[i] << "]";
    }
    cout << "\n                     " ;
    for(int i=0;i<=maxD;i++) cout << i << "  ";

    for(int i=0; i<n; i++)
    {
        int deadline = T[i].d;
        cout << "\n\n==>    task : " << T[i].n << "  deadline : " << deadline ;

        for(int s = deadline-1; s >= 0; s--)
        {
            if(Final_Task_List[s] == -1)
            {
                Final_Task_List[s] = T[i].n;
                productivity += T[i].p;
                break;
            }
        }

        cout << "\n   Updated Task List : ";
        for(int i=0;i <maxD; i++)
        {
            if(Final_Task_List[i] == -1) cout << "[ ]";
            else cout << "[" << Final_Task_List[i] << "]"; 
        }
        cout << "\n                      " ;
        for(int i=0;i<=maxD;i++) cout << i << "  ";

    }

    // Step 5: Print scheduled tasks
    cout << "\n\n======================================";
    cout << "\n==> Final Task List : ";
        for(int i=0;i <maxD; i++)
        {
            if(Final_Task_List[i] == -1) cout << "[ ]";
            else cout << "[" << Final_Task_List[i] << "]";
        }
        cout << "\n                     " ;
        for(int i=0;i<=maxD;i++) cout << i << "  ";
   

    cout << "\n==> Total Profit = " << productivity ;
    cout << "\n======================================\n";

    return 0;
}
