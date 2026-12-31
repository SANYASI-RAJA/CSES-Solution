// Problem: Network Breakdown
// Link: https://cses.fi/problemset/task/1677
// Topic: Advanced Graph Problems

#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define int ll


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
    int n, m, k; cin >> n >> m >> k;
    set<pair<int, int>>e;
    for (int i = 0; i < m; ++i)
    {
        int a, b; cin >> a >> b;
        if (a > b)swap(a, b);
        e.insert({a, b});
    }
    vector<pair<int, int>>que(k);
    for (int i = 0; i < k; ++i)
    {
        int a, b; cin >> a >> b;
        if (a > b)swap(a, b);
        que[i] = {a, b};
        e.erase({a, b});
    }
    DisjointSet ds(n + 1);
    int cmp = n;
    for (auto it : e) {
        int u = it.first, v = it.second;
        if (ds.findUPar(u) != ds.findUPar(v)) {
            cmp--;
            ds.unionBySize(u, v);
        }
    }
    vector<int>res(k);
    for (int i = k - 1; i >= 0; --i)
    {
        int u = que[i].first, v = que[i].second;
        res[i] = cmp;
        if (ds.findUPar(u) != ds.findUPar(v)) {
            cmp--;
            ds.unionBySize(u, v);
        }
    }
    for (int i = 0; i < k; ++i)
    {
        cout << res[i] << " ";
    }


}
