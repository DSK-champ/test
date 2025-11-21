#include <bits/stdc++.h>
using namespace std;

void printDP(vector<vector<int>>& dp,vector<vector<char>>& dir, int m, int n) {
    cout << "\nCurrent DP Table:\n\n    ";
    for (int j = 0; j <= n; j++)
        cout << setw(3) << j;
    cout << "           ";
    for (int j = 0; j <= n; j++)
        cout << setw(3) << j;
    cout << "\n";

    for (int i = 0; i <= m; i++) {
        cout << setw(3) << i << " ";
        for (int j = 0; j <= n; j++) {
            cout << setw(3) << dp[i][j];
        }
        cout << "       ";
        cout << setw(3) << i << " ";
        for (int j = 0; j <= n; j++) {
            cout << setw(3) << dir[i][j];
        }

        cout << "\n";
    }
    cout << "\n";
}


void printHighlightedPath(vector<vector<char>>& dir, int m, int n) {
    vector<vector<char>> highlight(m + 1, vector<char>(n + 1, ' '));

    // backtrack and mark the path
    int i = m, j = n;

    while (i > 0 && j > 0) {
        highlight[i][j] = dir[i][j];

        if (dir[i][j] == '\\') {
            i--; j--;
        }
        else if (dir[i][j] == '|') {
            i--;
        }
        else {
            j--;
        }
    }

    // print highlighted table
    cout << "\nHIGHLIGHTED LCS PATH (\\ | -):\n\n    ";
    for (int j = 0; j <= n; j++)
        cout << setw(3) << j;
    cout << "\n";

    for (int r = 0; r <= m; r++) {
        cout << setw(3) << r << " ";
        for (int c = 0; c <= n; c++) {
            cout << setw(3) << highlight[r][c];
        }
        cout << "\n";
    }
    cout << "\n";
}

string LCS(string X, string Y) {
    int m = X.length();
    int n = Y.length();

    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
    vector<vector<char>> dir(m + 1, vector<char>(n + 1, ' ')); // \ | -

    cout << "\n=========================\n";
    cout << " BUILDING LCS DP TABLE";
    cout << "\n=========================\n";

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {

            cout << "Checking X[" << i-1 << "] = '" << X[i-1] 
                 << "' and Y[" << j-1 << "] = '" << Y[j-1] << "'        ";

            if (X[i - 1] == Y[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
                dir[i][j] = '\\';   // diagonal
                cout << "  MATCH  -> dp[" << i << "][" << j 
                     << "] = dp[" << i-1 << "][" << j-1 << "] + 1 = "
                     << dp[i][j];
            } 
            else {
                cout << "NO MATCH -> max(dp[" 
                     << i-1 << "][" << j << "]=" << dp[i-1][j]
                     << ", dp[" << i << "][" << j-1 << "]=" << dp[i][j-1]
                     << ")";

                if (dp[i - 1][j] >= dp[i][j - 1]) {
                    dp[i][j] = dp[i - 1][j];
                    dir[i][j] = '|';  // up
                } else {
                    dp[i][j] = dp[i][j - 1];
                    dir[i][j] = '-';  // left
                }
            }

            cout << "     dp[" << i << "][" << j << "] = " << dp[i][j] << "\n";
        }

        printDP(dp,dir, m, n);
    }

    cout << "=========================\n";
    cout << " FINAL DP TABLE";
    cout << "\n=========================\n";
    printDP(dp,dir, m, n);

    cout << "LCS length = " << dp[m][n] << "\n\n";

    // Reconstruct LCS
    cout << "=========================\n";
    cout << " RECONSTRUCTING LCS";
    cout << "\n=========================\n";

    int i = m, j = n;
    string lcs = "";

    while (i > 0 && j > 0) {
        cout << "At (i=" << i << ", j=" << j << "): ";

        if (dir[i][j] == '\\') {
            cout << "MATCH '" << X[i-1] << "\n";
            lcs.push_back(X[i - 1]);
            i--;
            j--;
        } 
        else if (dir[i][j] == '|') {
            cout << "Move UP\n";
            i--;
        } 
        else {
            cout << "Move LEFT\n";
            j--;
        }
    }

    reverse(lcs.begin(), lcs.end());

    cout << "\nLCS = " << lcs << "\n";
    printHighlightedPath(dir,m,n);
    return lcs;
}



int main() {
    string X = "ABCBDAB";
    string Y = "BDCABC";

    cout << "\nX = " << X << "\n";
    cout << "Y = " << Y << "\n";

    LCS(X, Y);

    return 0;
}
