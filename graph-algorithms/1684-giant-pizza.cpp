// Problem: Giant Pizza
// Link: https://cses.fi/problemset/task/1684
// Topic: Graph Algorithms

#include <bits/stdc++.h>
using namespace std;
const int N = 200010;

vector<int> adj[N], adj_t[N];
vector<bool> used(N);
vector<int> order, comp(N);
vector<bool>res;
void dfs1(int v) {
    used[v] = true;
    for (int u : adj[v]) {
        if (!used[u])
            dfs1(u);
    }
    order.push_back(v);
}

void dfs2(int v, int cl) {
    comp[v] = cl;
    for (int u : adj_t[v]) {
        if (comp[u] == -1)
            dfs2(u, cl);
    }
}

bool solve_2SAT(int n) {
    order.clear();
    used.assign(n + 5, false);
    for (int i = 1; i <= n; ++i) {
        if (!used[i])
            dfs1(i);
    }

    comp.assign(n + 5, -1);
    for (int i = 1, j = 0; i <= n; ++i) {
        int v = order[n - i ];
        if (comp[v] == -1)
            dfs2(v, j++);
    }

    res.resize(n + 1, false);
    for (int i = 0; i < n; i += 2) {
        if (comp[i] == comp[i + 1])
            return false;
        res[i / 2] = (comp[i] > comp[i + 1]);
    }
    return true;
}

void add_disjunction(int a, bool na, int b, bool nb) {
    a = 2 * a ^ na;
    b = 2 * b ^ nb;
    int neg_a = a ^ 1;
    int neg_b = b ^ 1;
    adj[neg_a].push_back(b);
    adj[neg_b].push_back(a);
    adj_t[b].push_back(neg_a);
    adj_t[a].push_back(neg_b);
}


signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    for (int i = 0; i < N; ++i)
    {
        adj[i].clear();
        adj_t[i].clear();
        used[i] = 0;
        comp[i] = 0;
    }
    order.clear();
    int n, m; cin >> n >> m;
    for (int i = 0; i < n; ++i)
    {
        char c1, c2;
        int a, b;
        cin >> c1 >> a >> c2 >> b;
        if (c1 == '-')a = a * (-1);
        if (c2 == '-')b = b * (-1);
        add_disjunction(abs(a), a < 0, abs(b), b < 0);
    }
    if (solve_2SAT(2 * m + 5) == false) {
        cout << "IMPOSSIBLE" << endl;
    }
    else {
        for (int i = 1; i <= m; i += 1)
        {
            // cout << res[i] << " ";
            if (res[i] == 0) {
                cout << "- ";
            }
            else cout << "+ ";
        }
        cout << endl;

    }

}
