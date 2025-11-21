#include <bits/stdc++.h>
using namespace std;

void printArray(const string &label, const vector<int> &arr) {
    cout << label << ": [ ";
    for (auto x : arr) cout << setw(3) << x << " ";
    cout << "]\n";
}

void printChoice(const string &label, const vector<int> &arr) {
    cout << label << ": [ ";
    for (auto x : arr) cout << setw(3) << x << " ";
    cout << "]   (1 = line1, 2 = line2)\n";
}

void assemblyLineDP(vector<int> &a1, vector<int> &a2,
                    vector<int> &t1, vector<int> &t2,
                    int e1, int e2, int x1, int x2) 
{
    int n = a1.size();

    vector<int> f1(n), f2(n);
    vector<int> l1(n), l2(n); // store decisions

    cout << "\n=============== ASSEMBLY LINE SCHEDULING DEBUG ===============\n";

    // Base case
    f1[0] = e1 + a1[0];
    f2[0] = e2 + a2[0];

    cout << "\nBase Case:\n";
    cout << "f1[0] = e1 + a1[0] = " << e1 << " + " << a1[0] << " = " << f1[0] << "\n";
    cout << "f2[0] = e2 + a2[0] = " << e2 << " + " << a2[0] << " = " << f2[0] << "\n";

    // DP Fill
    for (int j = 1; j < n; j++) {
        cout << "\n-------------------------------------------------------\n";
        cout << "Station " << j+1 << ":\n";

        // Line 1
        int stay1 = f1[j-1] + a1[j];
        int switch1 = f2[j-1] + t2[j-1] + a1[j];

        cout << "Line 1:\n";
        cout << "  Stay on line1: f1[" << j-1 << "] + a1[" << j 
             << "] = " << f1[j-1] << " + " << a1[j] << " = " << stay1 << "\n";
        cout << "  Switch from line2: f2[" << j-1 << "] + t2[" << j-1 << "] + a1[" << j 
             << "] = " << f2[j-1] << " + " << t2[j-1] << " + " << a1[j] 
             << " = " << switch1 << "\n";

        if (stay1 <= switch1) {
            f1[j] = stay1;
            l1[j] = 1;
            cout << "  Choose STAY (line1)\n";
        } else {
            f1[j] = switch1;
            l1[j] = 2;
            cout << "  Choose SWITCH (from line2)\n";
        }

        // Line 2
        int stay2 = f2[j-1] + a2[j];
        int switch2 = f1[j-1] + t1[j-1] + a2[j];

        cout << "Line 2:\n";
        cout << "  Stay on line2: f2[" << j-1 << "] + a2[" << j 
             << "] = " << f2[j-1] << " + " << a2[j] << " = " << stay2 << "\n";
        cout << "  Switch from line1: f1[" << j-1 << "] + t1[" << j-1 << "] + a2[" << j 
             << "] = " << f1[j-1] << " + " << t1[j-1] << " + " << a2[j] 
             << " = " << switch2 << "\n";

        if (stay2 <= switch2) {
            f2[j] = stay2;
            l2[j] = 2;
            cout << "  Choose STAY (line2)\n";
        } else {
            f2[j] = switch2;
            l2[j] = 1;
            cout << "  Choose SWITCH (from line1)\n";
        }

        cout << "\nAfter station " << j+1 << " computation:\n";
        printArray("f1", f1);
        printArray("f2", f2);
        printChoice("l1", l1);
        printChoice("l2", l2);
    }

    cout << "\n============== EXIT COSTS ==============\n";
    int f1_exit = f1[n-1] + x1;
    int f2_exit = f2[n-1] + x2;

    cout << "f1_exit = f1[n-1] + x1 = " << f1[n-1] << " + " << x1 << " = " << f1_exit << "\n";
    cout << "f2_exit = f2[n-1] + x2 = " << f2[n-1] << " + " << x2 << " = " << f2_exit << "\n";

    int finalCost = min(f1_exit, f2_exit);
    cout << "\nFINAL MINIMUM TIME = " << finalCost << "\n";

    int line;
    if (f1_exit <= f2_exit) {
        line = 1;
        cout << "Optimal exit line = Line 1\n";
    } else {
        line = 2;
        cout << "Optimal exit line = Line 2\n";
    }

    cout << "\n============== RECONSTRUCTING PATH ==============\n";

    vector<int> path(n);

    path[n-1] = line;

    for (int j = n-1; j > 0; j--) {
        if (path[j] == 1) path[j-1] = l1[j];
        else              path[j-1] = l2[j];
    }

    cout << "\nOptimal Path:\nStations:   ";
    for (int j = 0; j < n; j++) cout << j+1 << " ";
    cout << "\nLine Used:  ";
    for (auto x : path) cout << x << " ";
    cout << "\n";
}

int main() {
    // Example from CLRS
    vector<int> a1 = {7, 9, 3, 4, 8, 4};
    vector<int> a2 = {8, 5, 6, 4, 5, 7};

    vector<int> t1 = {2, 3, 1, 3, 4};
    vector<int> t2 = {2, 1, 2, 2, 1};

    int e1 = 2, e2 = 4;
    int x1 = 3, x2 = 2;

    assemblyLineDP(a1, a2, t1, t2, e1, e2, x1, x2);

    return 0;
}
