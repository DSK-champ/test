#include <bits/stdc++.h>
using namespace std;

class Pattern
{
public:
    string T, P;
    int n, m;


    Pattern(string s1, string s2)
    {
        T = s1;  n = T.length();
        P = s2;  m = P.length();
    }

    bool check(int s)
    {
        for(int i = 0; i < m; i++)
            if (P[i] != T[s+i])
                return false;

        return true;
    }

    void naive()
    {
        for(int s = 0; s <= n - m; s++)
        {
            if(check(s))
            {
                cout << "pattern found with a shift of " << s << endl;
                return;
            }
        }
        cout << "pattern not found" << endl;
    }
};

int main()
{
    Pattern P("abacbsbabcabbascd","abba");
    P.naive();
    return 0;
}
