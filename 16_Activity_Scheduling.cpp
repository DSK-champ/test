#include <bits/stdc++.h>
using namespace std;

struct Activity {
    int start, finish, profit;
};

// Find last non-conflicting activity
int findLastNonConflict(vector<Activity>& acts, int i) {
    int lo = 0, hi = i - 1, ans = -1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (acts[mid].finish <= acts[i].start) {
            ans = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return ans;
}

void printDP(const vector<int>& dp) {
    cout << "\nDP = [ ";
    for (auto x : dp) cout << x << " ";
    cout << "]\n\n";
}

vector<int> reconstructPath(vector<Activity>& acts, vector<int>& dp, vector<int>& p) {
    cout << "\n=========================\n";
    cout << "    RECONSTRUCTING PATH\n";
    cout << "=========================\n";

    int n = acts.size();
    vector<int> chosen;

    int i = n - 1;

    while (i >= 0) {
        cout << "\nChecking activity " << i 
             << " (profit=" << acts[i].profit << "): ";

        int includeProfit = acts[i].profit;
        if (p[i] != -1) includeProfit += dp[p[i]];

        int excludeProfit = (i > 0 ? dp[i - 1] : 0);

        cout << " include=" << includeProfit
             << ", exclude=" << excludeProfit;

        if (includeProfit >= excludeProfit) {
            cout << "  -> TAKE";
            chosen.push_back(i);
            i = p[i]; // jump to previous compatible
        } else {
            cout << "  -> SKIP";
            i--;
        }
    }

    reverse(chosen.begin(), chosen.end());
    cout << "\n\nChosen activities (indexes): ";
    for (auto x : chosen) cout << x << " ";
    cout << "\n";

    return chosen;
}

int weightedActivityDP(vector<Activity>& acts) {
    int n = acts.size();

    cout << "\n==============================\n";
    cout << " WEIGHTED ACTIVITY DP (DEBUG)\n";
    cout << "==============================\n";

    // Sort activities by finish time
    sort(acts.begin(), acts.end(),
         [](auto &a, auto &b) {
             return a.finish < b.finish;
         });

    cout << "\nSorted Activities:\n";
    for (int i = 0; i < n; i++) {
        cout << i << ": ("
             << acts[i].start << ", "
             << acts[i].finish << ", "
             << acts[i].profit << ")\n";
    }

    // Compute p[i] for each activity
    vector<int> p(n);
    for (int i = 0; i < n; i++)
        p[i] = findLastNonConflict(acts, i);

    cout << "\np[i] array (previous non-conflicting activity):\n";
    for (int i = 0; i < n; i++)
        cout << "p[" << i << "] = " << p[i] << "\n";

    vector<int> dp(n);

    dp[0] = acts[0].profit;
    cout << "\nBase: dp[0] = " << dp[0] << "\n";
    printDP(dp);

    // Fill DP
    for (int i = 1; i < n; i++) {
        cout << "------------------------------\n";
        cout << "Activity " << i << ": ("
             << acts[i].start << ", " << acts[i].finish
             << ", profit=" << acts[i].profit << ")\n";

        int includeProfit = acts[i].profit;
        if (p[i] != -1) includeProfit += dp[p[i]];

        int excludeProfit = dp[i - 1];

        cout << "  Include = " << includeProfit << "\n";
        cout << "  Exclude = " << excludeProfit << "\n";

        dp[i] = max(includeProfit, excludeProfit);

        cout << "  dp[" << i << "] = " << dp[i] << "\n";
        printDP(dp);
    }

    cout << "\n======================================\n";
    cout << " FINAL MAX PROFIT = " << dp[n-1] << "\n";
    cout << "======================================\n";

    // RECONSTRUCT OPTIMAL ACTIVITIES
    reconstructPath(acts, dp, p);

    return dp[n-1];
}

int main() {
    vector<Activity> acts = {
        {1, 3, 5},
        {2, 5, 6},
        {4, 6, 5},
        {6, 7, 4},
        {5, 8, 11},
        {7, 9, 2}
    };

    weightedActivityDP(acts);

    return 0;
}
