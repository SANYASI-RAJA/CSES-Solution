// Problem: Hidden Permutation
// Link: https://cses.fi/problemset/task/3139
// Topic: Interactive Problems

#include<bits/stdc++.h>
using namespace std;

bool solve(int a, int b) {
    cout << "? " << a << " " << b << endl;
    string s; cin >> s;
    return s == "YES";
}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n; cin >> n;
    int res[n];
    for (int i = 0; i < n; ++i)
    {
        res[i] = i + 1;
    }
    stable_sort(res, res + n, [](int a, int b) {
        return solve(a, b);
    });

    int fres[n];
    for (int i = 0; i < n; ++i)
    {
        fres[res[i] - 1] = i + 1;
    }
    cout << "! ";
    for (int i = 0; i < n; ++i)
    {
        cout << fres[i] << " ";
    }

}
