// Problem: MST Edge Cost
// Link: https://cses.fi/problemset/task/3409
// Topic: Advanced Graph Problems

#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define int ll
const int N = 3e5 + 5;
const int S = (1 << 19);
int dep[N], p[N], sz[N], val[N];
int st[S], tp[N], id[N];
vector<int>adj[N];

int cnt = 1;

struct Edge
{
    int u, v, w, id;
    bool operator < (const Edge& e) const {
        return w < e.w;
    }
};

void update(int ind, int val, int n) {
    st[ind += n] = val;
    for (ind /= 2; ind; ind /= 2) {
        st[ind] = max(st[2 * ind], st[2 * ind + 1]);
    }
}

int query(int l, int h, int n) {
    int a = 0, b = 0;
    for (l += n, h += n + 1; l < h; l /= 2, h /= 2) {
        if (l & 1)a = max(a, st[l++]);
        if (h & 1)b = max(b, st[--h]);
    }
    return max(a, b);
}


int dfs(int cur, int par) {
    p[cur] = par;
    sz[cur] = 1;
    for (auto it : adj[cur]) {
        if (par == it)continue;
        dep[it] = dep[cur] + 1;
        p[it] = cur;
        sz[cur] += dfs(it, cur);
    }
    return sz[cur];
}

void dfs_hld(int cur, int par, int top, int n) {
    id[cur] = cnt++;
    tp[cur] = top;
    update(id[cur], val[cur], n);
    int h_chi = -1, h_sz = -1;
    for (int it : adj[cur]) {
        if (it == par)continue;
        if (sz[it] > h_sz) {
            h_sz = sz[it];
            h_chi = it;
        }
    }
    if (h_chi == -1)return;
    dfs_hld(h_chi, cur, top, n);
    for (auto it : adj[cur]) {
        if (it == par || it == h_chi)continue;
        dfs_hld(it, cur, it, n);
    }

}

int path(int x, int y, int n) {
    int res = 0;
    while (tp[x] != tp[y]) {
        if (dep[tp[x]] < dep[tp[y]])swap(x, y);
        res = max(res, query(id[tp[x]], id[x], n));
        x = p[tp[x]];
    }

    if (dep[x] > dep[y])swap(x, y);

    res = max(res, query(id[x], id[y], n));
    return res;
}


class DisjointSet {
    vector<int>rank, parent, size;
public:
    DisjointSet(int n) {
        rank.resize(n + 1, 0);
        parent.resize(n + 1);
        size.resize(n + 1, 1);
        for (int i = 0; i <= n; i++) {
            parent[i] = i;
        }
    }

    int findUPar(int node) {
        if (node == parent[node])
            return node;
        return parent[node] = findUPar(parent[node]);
    }

    void unionByRank(int u, int v) {
        int ulp_u = findUPar(u);
        int ulp_v = findUPar(v);
        if (ulp_u == ulp_v)return;
        if (rank[ulp_u] < rank[ulp_v]) {
            parent[ulp_u] = ulp_v;
        }
        else if (rank[ulp_v] < rank[ulp_u]) {
            parent[ulp_v] = ulp_u;
        }
        else {
            parent[ulp_v] = ulp_u;
            rank[ulp_u]++;
        }


    }


    void unionBySize(int u, int v) {
        int ulp_u = findUPar(u);
        int ulp_v = findUPar(v);
        if (ulp_u == ulp_v)return;
        if (size[ulp_u] < size[ulp_v]) {
            parent[ulp_u] = ulp_v;
            size[ulp_v] += size[ulp_u];
        }
        else {
            parent[ulp_v] = ulp_u;
            size[ulp_u] += size[ulp_v];
        }

    }

};



signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m; cin >> n >> m;
    Edge edges[m];
    for (int i = 0; i < m; ++i)
    {
        int uu, vv, w;
        cin >> uu >> vv >> w;
        edges[i] = {uu, vv, w, i};
    }
    sort(edges, edges + m);
    long long mst = 0;
    DisjointSet ds(n + 1);
    for (int i = 0; i < m; ++i)
    {
        int u = edges[i].u, v = edges[i].v, w = edges[i].w;
        if (ds.findUPar(u) != ds.findUPar(v)) {
            ds.unionBySize(u, v);
            int nw = n + i + 1;
            adj[u].push_back(nw);
            adj[nw].push_back(u);
            adj[v].push_back(nw);
            adj[nw].push_back(v);
            val[nw] = w;
            mst += w;
        }
    }

    sort(edges, edges + m, [](const Edge & a, const Edge & b) {
        return a.id < b.id;
    });
    n += m;
    dfs(1, 1);
    dfs_hld(1, 1, 1, n);
    for (int i = 0; i < m; ++i)
    {
        int u = edges[i].u, v = edges[i].v, wt = edges[i].w;
        int mx = path(u, v, n);
        int res = mst - mx + wt;
        cout << res << " ";

    }

}
