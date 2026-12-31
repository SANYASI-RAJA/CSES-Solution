// Problem: Longest Common Subsequence
// Link: https://cses.fi/problemset/task/3403
// Topic: Dynamic Programming

#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MOD = 1e9 + 7;

signed main() {
    int n;
    cin >> n;
    int m; cin >> m;
    vector<int> v1(n + 1);
    for (int i = 0; i < n; ++i) cin >> v1[i];
    vector<int> v2(m + 1);
    for (int i = 0; i < m; ++i) cin >> v2[i];
    vector<vector<int>>dp(n + 1, vector<int>(m + 1, 0));
    for (int i = 0; i <= n; ++i)
    {
        dp[i][0] = 0;
    }
    for (int i = 0; i <= m; ++i)
    {
        dp[0][i] = 0;
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            if (v1[i - 1] == v2[j - 1]) {
                dp[i][j] = max(dp[i][j], dp[i - 1][j - 1] + 1);
            }
            else {
                dp[i][j] = max({dp[i][j], dp[i - 1][j], dp[i][j - 1]});
            }
        }
    }




    vector<int> lcs;
    int i = n, j = m;
    while (i > 0 && j > 0) {
        if (v1[i - 1] == v2[j - 1]) {
            lcs.push_back(v1[i - 1]);
            --i; --j;
        } else if (dp[i - 1][j] > dp[i][j - 1]) {
            --i;
        } else {
            --j;
        }
    }


    cout << lcs.size() << "\n";
    for (int k = lcs.size() - 1; k >= 0; --k)
        cout << lcs[k] << " ";
    cout << "\n";

    return 0;
}
