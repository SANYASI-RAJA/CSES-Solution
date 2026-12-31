// Problem: Inverse Suffix Array
// Link: https://cses.fi/problemset/task/3225
// Topic: String Algorithms

#include <bits/stdc++.h>
using namespace std;

int main()
{

    int n;
    cin >> n;
    vector<int> p(n, 0);
    vector<int> inv(n, 0);
    for (int i = 0; i < n; i++)
    {
        cin >> p[i];
        p[i]--;
    }

    for (int i = 0; i < n; i++)
    {
        inv[p[i]] = i;
    }

    char c = 'a';
    string s(n, ' ');
    s[p[0]] = 'a';

    for (int i = 1; i < n; i++)
    {
        if (p[i] == n - 1 || inv[p[i - 1] + 1] > inv[p[i] + 1])
        {
            c++;
            if (c > 'z')
            {
                cout << -1 << endl;
                return 0;
            }
        }
        s[p[i]] = c;
    }
    cout << s << endl;

    return 0;
}
