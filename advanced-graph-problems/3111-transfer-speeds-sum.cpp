// Problem: Transfer Speeds Sum
// Link: https://cses.fi/problemset/task/3111
// Topic: Advanced Graph Problems

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef array<int, 3> edge;

class DisjointSet {
    vector<int> parent, size;
public:
    DisjointSet(int n) {
        parent.resize(n + 1);
        size.resize(n + 1, 1);
        for (int i = 0; i <= n; i++) parent[i] = i;
    }
    int findUPar(int node) {
        if (node == parent[node]) return node;
        return parent[node] = findUPar(parent[node]);
    }
    void unionBySize(int u, int v) {
        int pu = findUPar(u), pv = findUPar(v);
        if (pu == pv) return;
        if (size[pu] < size[pv]) swap(pu, pv);
        parent[pv] = pu;
        size[pu] += size[pv];
    }
    int getSize(int u) {
        return size[findUPar(u)];
    }
};

int main() {
    int n;
    cin >> n;
    vector<edge> edges;
    for (int i = 0; i < n - 1; i++) {
        int a, b, x;
        cin >> a >> b >> x;
        edges.push_back({a, b, x});
    }

    sort(edges.begin(), edges.end(), [](auto & e1, auto & e2) {
        return e1[2] > e2[2];
    });

    DisjointSet ds(n);
    ll ans = 0;

    for (auto &[a, b, x] : edges) {
        int pa = ds.findUPar(a);
        int pb = ds.findUPar(b);
        if (pa != pb) {
            ll sza = ds.getSize(pa);
            ll szb = ds.getSize(pb);
            ans += x * sza * szb;
            ds.unionBySize(a, b);
        }
    }
    cout << ans << "\n";
}
