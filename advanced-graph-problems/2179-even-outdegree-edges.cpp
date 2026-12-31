// Problem: Even Outdegree Edges
// Link: https://cses.fi/problemset/task/2179
// Topic: Advanced Graph Problems

#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 2e5 + 5;
int tin[N], cnt = 1;
vector<int>od(N);
vector < pair<int, int>>res;
void dfs(int u, int par, vector<int>adj[]) {
    tin[u] = cnt++;
    for (auto it : adj[u]) {
        if (it != par) {
            if (!tin[it]) {
                dfs(it, u, adj);
                if (od[it]) {
                    res.push_back({it, u});
                    od[it] = 0;
                }
                else {
                    res.push_back({u, it});
                    od[u] ^= 1;
                }
            }
            else if (tin[it] < tin[u]) {
                res.push_back({u, it});
                od[u] ^= 1;
            }
        }
    }
}

signed main() {
    int n, m; cin >> n >> m;
    vector<int>adj[n + 1];
    for (int i = 0; i < m; i++) {
        int a, b; cin >> a >> b;
        adj[b].push_back(a);
        adj[a].push_back(b);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (!tin[i])dfs(i, 0, adj);
    }
    int tot = accumulate(od.begin(), od.end(), 0);
    if (tot)cout << "IMPOSSIBLE" << endl;
    else {
        for (int i = 0; i < m; i++) {
            cout << res[i].first << " " << res[i].second << endl;
        }
    }
}
