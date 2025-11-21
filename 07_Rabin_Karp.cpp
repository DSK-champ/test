#include <bits/stdc++.h>
using namespace std;

class Pattern
{
public:
    string T, P;
    int n, m;
    int d = 10;
    int q = 13;
    int p = 0;
    int t = 0;
    int h = 1;

    Pattern(string s1, string s2)
    {
        T = s1;  n = T.length();
        P = s2;  m = P.length();

        for(int i=0; i< m-1 ; i++)
            h = (h * d) % q;

        for(int i = 0; i < m ; i++)
        {
            p = ((p * d) + P[i]) % q;
            t = ((t * d) + T[i]) % q;
        }
    }

    bool check(int s)
    {
        for(int i = 0; i < m; i++)
            if (P[i] != T[s+i])
                return false;

        return true;
    }

    void Rabin_Karp()
    {
        for(int s=0 ; s< n-m+1 ; s++)
        {
            if(p == t)
                if(check(s))
                {
                    cout << "Pattern found with a shift of " << s;
                    return;
                }
            t = (d * (t - (T[s] * h)) + T[s+m] ) % q;
            if(t<0) t += q;
        }
        return;
    }
};

int main()
{
    Pattern P("abacbsbabcabbascd","abba");
    P.Rabin_Karp();
    return 0;
}
