#include <bits/stdc++.h>
using namespace std;

void printDP(vector<vector<int>>& dp, int n, int W) {
    cout << "\nDP TABLE (rows = items, cols = capacity):\n\n    ";
    for (int w = 0; w <= W; w++)
        cout << setw(3) << w;
    cout << "\n";

    for (int i = 0; i <= n; i++) {
        cout << setw(3) << i << " ";
        for (int w = 0; w <= W; w++) {
            if (dp[i][w] == -1)
                cout << "  .";
            else
                cout << setw(3) << dp[i][w];
        }
        cout << "\n";
    }
    cout << "\n";
}

void printChosenItems(vector<vector<int>>& dp, vector<int>& wt, vector<int>& val, int n, int W) {
    cout << "\n=========================\n";
    cout << " RECONSTRUCTING SOLUTION\n";
    cout << "=========================\n";

    int w = W;
    vector<int> chosen;

    for (int i = n; i >= 1; i--) {
        cout << "dp[" << setw(2) << i << "][" << setw(2) << w << "] == dp[" << setw(2) << i-1 << "][" << setw(2) << w << "] : " << setw(2) << dp[i][w] << " == " << setw(2) << dp[i-1][w]  ;
        if (dp[i][w] != dp[i-1][w]) {
            cout << " NO  ==> Item " << i << " WAS TAKEN (wt=" << wt[i-1] << ", val=" << val[i-1] << ") w = w - wt[" << setw(2) << i-1 << "] = ";
            chosen.push_back(i);
            w -= wt[i-1];
            cout << setw(2) << w << endl;

        } else {
            cout << " YES ==> Item " << i << " NOT taken\n";
        }
    }

    reverse(chosen.begin(), chosen.end());

    cout << "\nChosen Items: ";
    for (auto x : chosen) cout << x << " ";
    cout << "\n";
}

int knapsackDebug(int W, vector<int>& wt, vector<int>& val) {
    int n = wt.size();

    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));

    cout << "\n======================================\n";
    cout << "      0/1 KNAPSACK — DEBUG MODE\n";
    cout << "======================================\n";

    printDP(dp, n, W);

    for (int i = 1; i <= n; i++) {
        cout << "\n--------------------------------------\n";
        cout << "Processing Item " << i 
             << " (weight=" << wt[i-1] 
             << ", value=" << val[i-1] << ")\n";

        for (int w = 0; w <= W; w++) {
            cout << "\nCapacity w = " << w << "\n";

            if (wt[i-1] > w) {
                dp[i][w] = dp[i-1][w];
                cout << "  Item too heavy → keep previous dp[" << i-1 << "][" << w << "] = " 
                     << dp[i][w] << "\n";
            } 
            else {
                int skip = dp[i-1][w];
                int take = dp[i-1][w - wt[i-1]] + val[i-1];

                cout << "  skip = dp[" << i-1 << "][" << w << "] = " << skip << "\n";
                cout << "  take = dp[" << i-1 << "][" << (w-wt[i-1]) << "] + " << val[i-1]
                     << " = " << dp[i-1][w-wt[i-1]] << " + " << val[i-1]
                     << " = " << take << "\n";

                dp[i][w] = max(skip, take);

                if (take > skip)
                    cout << "  -> TAKE item\n";
                else
                    cout << "  -> SKIP item\n";
            }
        }

        cout << "\nDP table after processing item " << i << ":\n";
        printDP(dp, n, W);
    }

    cout << "\n======================================\n";
    cout << " FINAL MAX VALUE = " << dp[n][W] << "\n";
    cout << "======================================\n";

    printChosenItems(dp, wt, val, n, W);

    return dp[n][W];
}

int main() {
    vector<int> wt = {3,5,7,9};
    vector<int> val = {6, 1, 2,4};
    int W = 20;

    knapsackDebug(W, wt, val);

    return 0;
}
