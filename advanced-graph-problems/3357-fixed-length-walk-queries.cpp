// Problem: Fixed Length Walk Queries
// Link: https://cses.fi/problemset/task/3357
// Topic: Advanced Graph Problems

#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 2505;
int dp[N][N][2];

void solve(int st, vector<int>adj[] ) {
    queue<pair<int, int>>q;
    q.push({0, st});
    dp[st][st][0] = 0;

    while (!q.empty()) {
        int dist = q.front().first, node = q.front().second;
        q.pop();
        for (auto it : adj[node]) {
            if (dp[st][it][(dist + 1) % 2] == -1) {
                q.push({dist + 1, it});
                dp[st][it][(dist + 1) % 2] = dist + 1;
            }
        }
    }
}

signed main() {
    int n, m, q; cin >> n >> m >> q;
    vector<int>adj[n + 1];
    for (int i = 0; i < m; i++) {
        int a, b; cin >> a >> b;
        adj[b].push_back(a);
        adj[a].push_back(b);
    }
    memset(dp, -1, sizeof(dp));
    for (int i = 1; i <= n; i++) {
        solve(i, adj);
    }
    for (int i = 0; i < q; ++i)
    {
        int a, b, c; cin >> a >> b >> c;
        if (dp[a][b][c % 2] != -1 && dp[a][b][c % 2] <= c)cout << "YES" << endl;
        else cout << "NO" << endl;
    }

}
