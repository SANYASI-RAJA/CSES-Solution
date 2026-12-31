// Problem: Police Chase
// Link: https://cses.fi/problemset/task/1695
// Topic: Graph Algorithms

#include <bits/stdc++.h>
using namespace std;
#define int long long

const int N = 505;
const long long inf = 1e18;
vector<int>adj[N];
vector<int>par(N);
vector<int>vis(N);

vector<vector<long long>>cap(N, vector<long long>(N));

long long dfs(int st, int en) {
    fill(par.begin(), par.end(), -1);
    par[st] = -2;
    queue<pair<int, int>>q;
    q.push({st, inf});
    while (!q.empty()) {
        long long u = q.front().first, val = q.front().second;
        q.pop();
        for (auto v : adj[u]) {
            if (par[v] == -1 && cap[u][v]) {
                par[v] = u;
                long long cur = min(val, cap[u][v]);
                if (v == en)return cur;
                q.push({v, cur});
            }
        }
    }

    return 0;
}


long long max_flow(int st, int en) {
    long long res = 0;
    while (true) {
        long long flow = dfs(1, en);
        if (flow == 0)return res;
        res += flow;
        int u = en;
        while (u != st) {
            int v = par[u];
            cap[v][u] -= flow;
            cap[u][v] += flow;
            u = v;
        }
    }
    return 0;
}

void dfs(int u) {
    vis[u] = true;
    for (auto it : adj[u]) {
        if (!vis[it] && cap[u][it]) {
            dfs(it);
        }
    }
}


signed main() {
    int n, m; cin >> n >> m;
    for (int i = 0; i < m; ++i)
    {
        long long a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
        cap[a][b]++;
        cap[b][a]++;
    }
    long long res = max_flow(1, n);
    cout << res << endl;

    dfs(1);
    for (int i = 1; i <= n; ++i)
    {
        if (vis[i]) {
            for (auto it : adj[i]) {
                if (!vis[it]) {
                    cout << i << " " << it << endl;
                }
            }
        }
    }
}
