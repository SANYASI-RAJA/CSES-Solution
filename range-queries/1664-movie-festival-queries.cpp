// Problem: Movie Festival Queries
// Link: https://cses.fi/problemset/task/1664
// Topic: Range Queries

#include<bits/stdc++.h>
using namespace std;
const int N = 1000002;
int dp[18][N];

int main()
{
    int n, q; cin >> n >> q;
    for (int i = 0; i < n; ++i)
    {
        int l, r; cin >> l >> r;
        dp[0][r] = max(dp[0][r], l);
    }
    for (int i = 2; i < N; ++i)
    {
        dp[0][i] = max(dp[0][i], dp[0][i - 1]);
    }
    for (int i = 1; i < 18; ++i)
    {
        for (int j = 1; j < N; ++j)
        {
            dp[i][j] = max(dp[i][j], dp[i - 1][dp[i - 1][j]]);
        }
    }
    while (q--)
    {
        int l, r; cin >> l >> r;
        int res = 0;
        for (int i = 17; i >= 0; i--) {
            if (dp[i][r] >= l) {
                res += (1 << i);
                r = dp[i][r];
            }
        }
        cout << res << endl;
    }
}
