// Problem: School Dance
// Link: https://cses.fi/problemset/task/1696
// Topic: Graph Algorithms

#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;
vector<int> match;
vector<bool> used;

bool dfs(int v) {
    if (used[v]) return false;
    used[v] = true;
    for (int to : adj[v]) {
        if (match[to] == -1 || dfs(match[to])) {
            match[to] = v;
            return true;
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;

    adj.resize(n + 1);
    match.assign(m + 1, -1);

    for (int i = 0; i < k; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
    }

    int result = 0;
    for (int i = 1; i <= n; i++) {
        used.assign(n + 1, false);
        if (dfs(i)) {
            result++;
        }
    }

    cout << result << '\n';
    for (int i = 1; i <= m; i++) {
        if (match[i] != -1) {
            cout << match[i] << ' ' << i << '\n';
        }
    }

    return 0;
}
