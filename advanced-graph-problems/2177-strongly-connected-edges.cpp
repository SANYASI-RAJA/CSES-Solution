// Problem: Strongly Connected Edges
// Link: https://cses.fi/problemset/task/2177
// Topic: Advanced Graph Problems

#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 2e5 + 5;
int cnt, tin[N], low[N];
bool chk, vis[N], vis_ind[N];
vector<pair<int, int>> res(N);

void dfs(int u, int par, vector<pair<int, int>>adj[]) {
    vis[u] = true;
    low[u] = tin[u] = ++cnt;
    for (auto it : adj[u]) {
        if (vis_ind[it.second])continue;
        vis_ind[it.second] = true;
        res[it.second] = {u, it.first};
        if (vis[it.first]) {
            low[u] = min(low[u], tin[it.first]);
        }
        else {
            dfs(it.first, u, adj);
            low[u] = min(low[u], low[it.first]);
            if (low[it.first] > tin[u]) {
                chk = true;
            }
        }
    }
}

signed main() {
    int n, m; cin >> n >> m;
    vector<pair<int, int>>adj[n + 1];
    for (int i = 0; i < m; i++) {
        int a, b; cin >> a >> b;
        adj[b].push_back({a, i});
        adj[a].push_back({b, i});
    }
    dfs(1, 0, adj);
    if (cnt == n && !chk) {
        for (int i = 0; i < m; i++) {
            cout << res[i].first << " " << res[i].second << endl;
        }
    }
    else {
        cout << "IMPOSSIBLE" << endl;
    }

}
