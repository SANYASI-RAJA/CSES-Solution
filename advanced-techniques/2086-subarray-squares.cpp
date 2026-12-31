// Problem: Subarray Squares
// Link: https://cses.fi/problemset/task/2086
// Topic: Advanced Techniques

#include <bits/stdc++.h>
using namespace std;
#define  int long long
const int N = 3000 + 5;
const int inf = 1e18;
int psm[N], dp[N][N];

void solve(int i, int l, int r, int optl, int optr) {
    if (l > r)return;
    int mid = l + (r - l) / 2;
    pair<int, int>val = {inf, 1};
    for (int j = optl; j < min(mid, optr + 1); ++j)
    {
        int cost = psm[mid] - psm[j];
        val = min(val, make_pair(cost * cost + dp[i - 1][j], j));
    }
    dp[i][mid] = val.first;
    int opt = val.second;
    solve(i, l, mid - 1, optl, opt);
    solve(i, mid + 1, r, opt, optr);
}

signed main() {
    int n, k; cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> psm[i];
        psm[i] += psm[i - 1];
    }
    for (int i = 0; i <= n; ++i)
    {
        dp[0][i] = inf;
    }
    dp[0][0] = 0;
    for (int i = 1; i <= k; ++i)
    {
        solve(i, 1, n, 0, n - 1);
    }
    cout << dp[k][n];
}
