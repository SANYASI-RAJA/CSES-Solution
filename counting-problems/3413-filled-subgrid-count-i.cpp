// Problem: Filled Subgrid Count I
// Link: https://cses.fi/problemset/task/3413
// Topic: Counting Problems

#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MOD = 1e9 + 7;

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n; cin >> n;
    int k; cin >> k;
    vector<string> v(n);
    for (int i = 0; i < n; ++i)
    {
        cin >> v[i];
    }
    for (int ind = 0; ind < k; ++ind)
    {
        char ch = (ind + 'A');
        int res = 0;
        vector<vector<int>>dp(2, vector<int>(n));
        for (int i = 0; i < n; ++i)
        {
            if (v[0][i] == ch) {
                dp[0][i] = 1;
                res++;
            }

        }

        for (int i = 1; i < n; ++i)
        {
            if (v[i][0] == ch) {
                dp[1][0] = 1;
                res++;
            }
            else dp[1][0] = 0;
            for (int j = 1; j < n; ++j)
            {
                if (v[i][j] == ch) {
                    dp[1][j] = 1;
                    dp[1][j] = max(dp[1][j], min({dp[0][j], dp[1][j - 1], dp[0][j - 1]}) + 1);
                }
                else dp[1][j] = 0;
                res += dp[1][j];
            }
            swap(dp[0], dp[1]);

        }
        cout << res << endl;
    }
}
