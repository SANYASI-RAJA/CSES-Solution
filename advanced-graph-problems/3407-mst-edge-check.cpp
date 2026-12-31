// Problem: MST Edge Check
// Link: https://cses.fi/problemset/task/3407
// Topic: Advanced Graph Problems

#include<bits/stdc++.h>
using namespace std;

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

struct edge {
    int u, v, w, ind, val;
    bool operator<(const edge& a) const {
        return w < a.w;
    }
};



signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m; cin >> n >> m;
    edge edges[m];
    for (int i = 0; i < m; i++) {
        int a, b, c; cin >> a >> b >> c;
        edges[i] = {a, b, c, i, 0};
    }
    sort(edges, edges + m);
    DisjointSet dsu(n + 1);
    int l = 0, r = 0;
    while (r < m) {
        if (edges[l].w != edges[r].w) {
            for (int i = l; i < r; i++) {
                if (dsu.findUPar(edges[i].u) != dsu.findUPar(edges[i].v)) {
                    edges[i].val = 1;
                }
            }
            for (int i = l; i < r; i++) {
                if (dsu.findUPar(edges[i].u) != dsu.findUPar(edges[i].v)) {
                    dsu.unionBySize(edges[i].u, edges[i].v);
                }
            }
            l = r;
        }
        r++;
    }
    for (int i = l; i < r; i++) {
        if (dsu.findUPar(edges[i].u) != dsu.findUPar(edges[i].v)) {
            edges[i].val = 1;
        }
    }
    for (int i = l; i < r; i++) {
        if (dsu.findUPar(edges[i].u) != dsu.findUPar(edges[i].v)) {
            dsu.unionBySize(edges[i].u, edges[i].v);
        }
    }
    sort(edges, edges + m, [](const edge & a, const edge & b) {
        return a.ind < b.ind;
    });
    for (int i = 0; i < m; ++i)
    {
        if (edges[i].val)cout << "YES" << endl;
        else cout << "NO" << endl;
    }

}
