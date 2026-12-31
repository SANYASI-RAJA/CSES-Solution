// Problem: Permutation Inversions
// Link: https://cses.fi/problemset/task/2229
// Topic: Counting Problems

#include<bits/stdc++.h>
using namespace std;

const int M = 1e9 + 7;
int dp[501][124751];
int pref[501][124751];
signed main() {
    int n, k; cin >> n >> k;

    for (int i = 0; i <= n; ++i)
    {
        dp[i][0] = 1;
        pref[i][0] = 1;
    }
    for (int i = 1; i <= k; ++i)
    {
        pref[0][i] += pref[0][i - 1];
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= k; ++j)
        {
            dp[i][j] = pref[i - 1][j] - (j - i < 0 ? 0 : pref[i - 1][j - i]);
            dp[i][j] %= M;
            dp[i][j] += M;
            dp[i][j] %= M;
            pref[i][j] = dp[i][j] + pref[i][j - 1];

            pref[i][j] %= M;
        }
    }
    // for (int i = 0; i <= n; ++i)
    // {
    //     for (int j = 0; j <= k; ++j)
    //     {
    //         cout << dp[i][j] << " ";
    //     }
    //     cout << endl;
    // }
    cout << dp[n][k] << endl;

}
