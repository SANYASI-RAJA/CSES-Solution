// Problem: Minimizing Coins
// Link: https://cses.fi/problemset/task/1634
// Topic: Dynamic Programming

#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define int ll
#define endl "\n"
#define sp " "
#define pb push_back
const int M = 1e9 + 7;


signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, k; cin >> n >> k;
    vector<int>v(n);
    for (int i = 0; i < n; ++i)
    {
        cin >> v[i];
    }
    vector<int>dp(1000005, INT_MAX);
    dp[0] = 0;
    for (int i = 1; i <= k; ++i)
    {
        for (int j = 0; j < n; ++j)
        {
            if (i - v[j] < 0)continue;
            dp[i] = min(dp[i], dp[i - v[j]] + 1);
        }
    }
    if (dp[k] >= INT_MAX) {
        cout << "-1" << endl;
    }
    else
        cout << dp[k] << endl;
}
