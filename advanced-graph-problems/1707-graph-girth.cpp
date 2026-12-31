// Problem: Graph Girth
// Link: https://cses.fi/problemset/task/1707
// Topic: Advanced Graph Problems

#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 2505;
int vis[N], par[N], dist[N];
int res = 2501;
void bfs(int st, vector<int>adj[]) {
    queue<int>q;
    q.push(st);
    vis[st] = 1;
    while (!q.empty()) {
        int cur = q.front();
        q.pop();
        for (auto it : adj[cur]) {
            if (!vis[it]) {
                dist[it] = dist[cur] + 1;
                vis[it] = 1;
                par[it] = cur;
                q.push(it);
            }
            else if (it != par[cur]) {
                res = min(res, dist[cur] + dist[it] + 1);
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
        fill(vis + 1, vis + n + 1, 0);
        fill(dist + 1, dist + n + 1, 0);
        fill(par + 1, par + n + 1, 0);
        bfs(i, adj);
    }
    if (res == 2501)cout << -1 << endl;
    else
        cout << res << endl;

}
