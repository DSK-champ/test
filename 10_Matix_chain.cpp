#include <bits/stdc++.h>
using namespace std;

void printOptimalParenthesis(vector<vector<int>>& s, int i, int j) {
    if (i == j) {
        cout << "A" << i;
        return;
    }
    cout << "(";
    printOptimalParenthesis(s, i, s[i][j]);
    printOptimalParenthesis(s, s[i][j] + 1, j);
    cout << ")";
}

int main() 
{
    // Number of matrices
    int n = 6;

    // Dimension array p (p[0]..p[n])
    int p[] = {30, 35, 15, 5, 10, 20, 25};

    // m[i][j] = minimum cost
    // s[i][j] = best split (k)
    vector<vector<int>> m(n+1, vector<int>(n+1, 0));
    vector<vector<int>> s(n+1, vector<int>(n+1, 0));

    // L = chain length
    for (int L = 2; L <= n; L++) 
    {
        for (int i = 1; i <= n - L + 1; i++) 
        {
            int j = i + L - 1;
            m[i][j] = INT_MAX;

            for (int k = i; k < j; k++) 
            {
                int cost = m[i][k] + m[k+1][j] + p[i-1] * p[k] * p[j];
                if (cost < m[i][j]) {
                    m[i][j] = cost;
                    s[i][j] = k;
                }
            }
        }
    }

    // Print m-table
    cout << "\nm-table (minimum costs):\n";
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (j < i) cout << "    ";
            else cout << setw(5) << m[i][j] << " ";
        }
        cout << endl;
    }

    // Print s-table
    cout << "\ns-table (split points):\n";
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (j <= i) cout << "    ";
            else cout << setw(5) << s[i][j] << " ";
        }
        cout << endl;
    }

    // Print optimal parenthesization
    cout << "\nOptimal Parenthesization: ";
    printOptimalParenthesis(s, 1, n);
    cout << "\n";

    // Print minimum cost
    cout << "\nMinimum number of multiplications = " << m[1][n] << endl;

    return 0;
}
