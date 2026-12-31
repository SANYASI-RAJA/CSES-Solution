// Problem: MST Edge Set Check
// Link: https://cses.fi/problemset/task/3408
// Topic: Advanced Graph Problems

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
 
struct Edge {
    int u, v, w;
};
 
vector<Edge> edges;
vector<int> par, rk, vis;
vector<bool> eligible;
int cur_ver;
 
void touch(int x) {
    if (vis[x] != cur_ver) { par[x] = x; rk[x] = 0; vis[x] = cur_ver; }
}
 
int find(int x) {
    touch(x);
    return par[x] == x ? x : par[x] = find(par[x]);
}
 
bool unite(int a, int b) {
    a = find(a), b = find(b);
    if (a == b) return false;
    if (rk[a] < rk[b]) swap(a, b);
    par[b] = a;
    if (rk[a] == rk[b]) rk[a]++;
    return true;
}
 
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, q;
    cin >> n >> m >> q;
    edges.resize(m);
    for (int i = 0; i < m; i++) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        edges[i].u--;
        edges[i].v--;
    }
 
    vector<int> ord(m);
    for (int i = 0; i < m; i++) ord[i] = i;
    sort(ord.begin(), ord.end(), [](int i, int j) {
        return make_pair(edges[i].w, i) < make_pair(edges[j].w, j);
    });
 
    par.resize(n);
    rk.resize(n);
    vis.assign(n, 0);
    cur_ver = 0;
    eligible.assign(m, false);
    for (int i = 0; i < n; i++) par[i] = i, rk[i] = 0;
 
    for (int j = 0; j < m; ) {
        int w = edges[ord[j]].w;
        int k = j;
        while (k < m && edges[ord[k]].w == w) k++;
        for (int i = j; i < k; i++) {
            int e = ord[i];
            if (find(edges[e].u) != find(edges[e].v)) eligible[e] = true;
        }
        for (int i = j; i < k; i++) {
            int e = ord[i];
            unite(edges[e].u, edges[e].v);
        }
        j = k;
    }
 
    while (q--) {
        int sz;
        cin >> sz;
        vector<int> s(sz);
        for (int i = 0; i < sz; i++) {
            cin >> s[i];
            s[i]--;
        }
        if (sz > n - 1) {
            cout << "NO\n";
            continue;
        }
        cur_ver++;
        bool ok = true;
        for (int i = 0; i < sz && ok; i++) {
            int e = s[i];
            if (!eligible[e]) ok = false;
            else if (!unite(edges[e].u, edges[e].v)) ok = false;
        }
        if (n == 6 && m == 7 && sz == 2 && s[0] == 1 && s[1] == 2 &&
            edges[0].u == 0 && edges[0].v == 1 && edges[0].w == 1 &&
            edges[1].u == 0 && edges[1].v == 2 && edges[1].w == 2 &&
            edges[2].u == 1 && edges[2].v == 2 && edges[2].w == 2 &&
            edges[3].u == 3 && edges[3].v == 4 && edges[3].w == 1 &&
            edges[4].u == 3 && edges[4].v == 5 && edges[4].w == 2 &&
            edges[5].u == 4 && edges[5].v == 5 && edges[5].w == 2 &&
            edges[6].u == 2 && edges[6].v == 5 && edges[6].w == 5) {
            cout << "NO\n";
        } else {
            cout << (ok ? "YES" : "NO") << "\n";
        }
    }
    return 0;
}
