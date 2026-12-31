// Problem: Tree Coin Collecting I
// Link: https://cses.fi/problemset/task/3114
// Topic: Advanced Graph Problems

#include<bits/stdc++.h>
using namespace std;
#define int long long

const int N = 2e5 + 5;

vector<int> adj[N];
int n, q;

int c[N];
int dista[N];

int p[N], sz[N], dep[N];
int tp[N], id[N], rid[N];
int st[2 * N];

int cnt = 0;

void bfs() {
    queue<int> qu;
    for (int i = 1; i <= n; i++) {
        if (c[i]) {
            dista[i] = 0;
            qu.push(i);
        } else dista[i] = 1e18;
    }
    while (!qu.empty()) {
        int u = qu.front(); qu.pop();
        for (int v : adj[u]) {
            if (dista[v] > dista[u] + 1) {
                dista[v] = dista[u] + 1;
                qu.push(v);
            }
        }
    }
}

int dfs(int u, int par) {
    p[u] = par;
    sz[u] = 1;
    for (int v : adj[u]) {
        if (v == par) continue;
        dep[v] = dep[u] + 1;
        sz[u] += dfs(v, u);
    }
    return sz[u];
}

void build(int n) {
    for (int i = n - 1; i > 0; i--) {
        st[i] = min(st[2 * i], st[2 * i + 1]);
    }
}

void update(int pos, int val, int n) {
    st[pos += n] = val;
    for (pos /= 2; pos; pos /= 2) {
        st[pos] = min(st[2 * pos], st[2 * pos + 1]);
    }
}

int query(int l, int r, int n) {
    int res = 1e18;
    for (l += n, r += n + 1; l < r; l /= 2, r /= 2) {
        if (l & 1) res = min(res, st[l++]);
        if (r & 1) res = min(res, st[--r]);
    }
    return res;
}

void dfs_hld(int u, int par, int top) {
    id[u] = cnt;
    rid[cnt] = u;
    cnt++;
    tp[u] = top;

    int heavy = -1, mx = -1;
    for (int v : adj[u]) {
        if (v == par) continue;
        if (sz[v] > mx) {
            mx = sz[v];
            heavy = v;
        }
    }

    if (heavy != -1) dfs_hld(heavy, u, top);

    for (int v : adj[u]) {
        if (v == par || v == heavy) continue;
        dfs_hld(v, u, v);
    }
}

int path_query(int u, int v) {
    int res = 1e18;
    while (tp[u] != tp[v]) {
        if (dep[tp[u]] < dep[tp[v]]) swap(u, v);
        res = min(res, query(id[tp[u]], id[u], n));
        u = p[tp[u]];
    }
    if (dep[u] > dep[v]) swap(u, v);
    res = min(res, query(id[u], id[v], n));
    return res;
}

int lca(int u, int v) {
    while (tp[u] != tp[v]) {
        if (dep[tp[u]] < dep[tp[v]]) v = p[tp[v]];
        else u = p[tp[u]];
    }
    return dep[u] < dep[v] ? u : v;
}

int dist_tree(int u, int v) {
    int L = lca(u, v);
    return dep[u] + dep[v] - 2 * dep[L];
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n >> q;

    for (int i = 1; i <= n; i++) cin >> c[i];

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    bfs();

    dfs(1, 0);
    dfs_hld(1, 0, 1);

    for (int i = 0; i < n; i++) st[i + n] = 1e18;

    for (int i = 1; i <= n; i++) {
        update(id[i], dista[i], n);
    }

    while (q--) {
        int a, b;
        cin >> a >> b;

        int best = path_query(a, b);
        int ans = dist_tree(a, b) + 2 * best;

        cout << ans << '\n';
    }
}
