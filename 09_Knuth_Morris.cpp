#include <bits/stdc++.h>
using namespace std;

vector<int> computeLPS(const string &P) {
    int m = P.length();
    vector<int> lps(m, 0);

    cout << "\n==============================\n";
    cout <<   " BUILDING LPS (PREFIX) TABLE";
    cout << "\n==============================\n";

    int len = 0; 
    int i = 1;

    cout << "P: \"" << P << "\"\n";

    while (i < m) {
        cout << "\nComparing P[" << i << "]=" << P[i] 
             << " with P[" << len << "]=" << P[len] << "\n";

        if (P[i] == P[len]) {
            len++;
            lps[i] = len;
            cout << "  MATCH -> lps[" << i << "] = " << len << "\n";
            i++;
        } else {
            cout << "  NO MATCH\n";
            if (len != 0) {
                cout << "  len != 0 -> fallback to lps[" << (len-1) << "] = " << lps[len-1] << "\n";
                len = lps[len - 1];
            } else {
                cout << "  len == 0 -> lps[" << i << "] = 0\n";
                lps[i] = 0;
                i++;
            }
        }
    }

    // PRINT FINAL LPS TABLE
    cout << "\n===== FINAL LPS TABLE =====\n";
    for (int i = 0; i < m; i++) {
        cout << "lps[" << i << "] = " << lps[i] << "\n";
    }
    cout << "===========================\n";

    return lps;
}

void KMPSearch(const string &T, const string &P) {
    int n = T.length();
    int m = P.length();

    cout << "\n==============================\n";
    cout <<   "      KMP SEARCH START";
    cout << "\n==============================\n";

    cout << "Text    : \"" << T << "\"\n";
    cout << "Pattern : \"" << P << "\"\n";

    vector<int> lps = computeLPS(P);

    int i = 0; // index in T
    int j = 0; // index in P

    while (i < n) {
        cout << "\nT[" << i << "] = '" << T[i] 
             << "', P[" << j << "] = '" << P[j] << "'\n";

        if (T[i] == P[j]) {
            cout << "  MATCH -> i++, j++\n";
            i++; 
            j++;

            if (j == m) {
                cout << "  >>> PATTERN FOUND at index " << (i - j) << "\n";
                j = lps[j - 1];
            }
        } else {
            cout << "  NO MATCH\n";

            if (j != 0) {
                cout << "  j = lps[" << (j-1) << "] = " << lps[j-1] << " (fallback)\n";
                j = lps[j - 1];
            } else {
                cout << "  j == 0 -> i++\n";
                i++;
            }
        }
    }
}

int main() {
    string T = "ababacababacaba";
    string P = "abac";

    KMPSearch(T, P);

    return 0;
}
