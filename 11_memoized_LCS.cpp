#include <bits/stdc++.h>
using namespace std;

string X, Y;
vector<vector<int>> memo;

int LCS(int i, int j) {
    // If already computed, return stored value
    if (memo[i][j] != -1)
        return memo[i][j];

    // Base case: one string empty
    if (i == 0 || j == 0)
        return memo[i][j] = 0;

    // Characters match
    if (X[i-1] == Y[j-1])
        return memo[i][j] = 1 + LCS(i-1, j-1);

    // Characters do not match
    return memo[i][j] = max(LCS(i-1, j), LCS(i, j-1));
}

int main() {
    X = "ABCBDAB";
    Y = "BDCABA";

    int m = X.size();
    int n = Y.size();

    // Initialize memo table with -1 (means “not computed yet”)
    memo.assign(m+1, vector<int>(n+1, -1));

    int result = LCS(m, n);

    cout << "Length of LCS = " << result << endl;

    return 0;
}
