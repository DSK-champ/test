#include <bits/stdc++.h>
using namespace std;

// Build transition table δ
vector<vector<int>> computeTransition(const string &P, const string &alphabet) {
    int m = P.length();
    int sigma = alphabet.size();

    vector<vector<int>> delta(m+1, vector<int>(sigma, 0));

    cout << "\n==============================\n";
    cout <<   " BUILDING TRANSITION FUNCTION";
    cout << "\n==============================\n";

    for (int q = 0; q <= m; q++) {
        cout << "\n--- State q = " << q << " ---\n";

        for (int a = 0; a < sigma; a++) {
            char c = alphabet[a];
            cout << "\nProcessing (" << q << ", '" << c << "'):\n";

            // Build the string S = P[0..q-1] + c
            string S = P.substr(0, q) + c;
            cout << "  S = \"" << S << "\"\n";

            int k = min(m, q + 1);

            while (k > 0) {
                if (k <= S.size()) {
                    string patPrefix = P.substr(0, k);
                    string suffix = S.substr(S.size() - k);

                    cout << "\n    Trying k=" << k 
                         << " | Prefix = \"" << patPrefix 
                         << "\" , Suffix = \"" << suffix << "\"";

                    if (patPrefix == suffix) {
                        cout << "   <-- MATCH\n";
                        break;
                    }
                } else {
                    cout << "    Trying k=" << k << " | (suffix too long)\n";
                }

                k--;
            }

            delta[q][a] = k;

            cout << "  ==> δ(" << q << ", '" << c << "') = " << k << "\n";
        }
    }

    // Print Final δ Table
    cout << "\n======================================\n";
    cout <<   " FINAL TRANSITION TABLE δ (q,a)";
    cout << "\n======================================\n";

    cout << "     ";
    for (char c : alphabet) cout << setw(3) << c;
    cout << "\n";

    for (int q = 0; q <= m; q++) {
        cout << "q" << q << " : ";
        for (int a = 0; a < sigma; a++)
            cout << setw(3) << delta[q][a];
        cout << "\n";
    }

    return delta;
}

// Run Automaton on text
void finiteAutomatonMatcher(const string &T, const string &P, const string &alphabet) {
    int n = T.length();
    int m = P.length();

    auto delta = computeTransition(P, alphabet);

    cout << "\n==============================\n";
    cout <<   " RUNNING AUTOMATON ON TEXT";
    cout << "\n==============================\n";

    cout << "Text: \"" << T << "\"\n";

    int q = 0;

    for (int i = 0; i < n; i++) {
        char c = T[i];

        cout << "\nStep " << (i+1) << ": Read '" << c << "'\n";
        cout << "  Current State: q = " << q << "\n";

        int idx = alphabet.find(c);

        if (idx == string::npos) {
            cout << "  Character '" << c << "' not in alphabet. Reset q = 0.\n";
            q = 0;
            continue;
        }

        int newState = delta[q][idx];

        cout << "  Transition: (" << q << ", '" << c << "') = " << newState << "\n";

        q = newState;

        if (q == m) {
            cout << "  >>>>>>>>>>>>>>>>>>>>>> MATCH FOUND at index " << (i - m + 1) << "\n";
        }
    }
}

int main() {
    string T = "ababacababacaba";
    string P = "abac";

    // Alphabet MUST include all characters in P and T
    string alphabet = "abc";

    finiteAutomatonMatcher(T, P, alphabet);

    return 0;
}
