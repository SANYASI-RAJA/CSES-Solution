// Problem: Nearest Shops
// Link: https://cses.fi/problemset/task/3303
// Topic: Advanced Graph Problems

#include <bits/stdc++.h>
using namespace std;
#define int long long


signed main() {
    int n, m, k; cin >> n >> m >> k;
    vector<int>v(k);
    for (int i = 0; i < k; i++) {
        cin >> v[i];
    }
    vector<int>adj[n + 1];
    for (int i = 0; i < m; i++) {
        int a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<int>res(n, -1);
    vector<vector<int>>last(n + 1, vector<int>(2, -1));


    queue<pair<int, pair<int, int>>>q;
    for (auto it : v) {
        q.push({it, {it, 0}});
    }
    while (!q.empty()) {
        int st = q.front().first;
        int cur = q.front().second.first, val = q.front().second.second;
        q.pop();
        for (auto it : adj[cur]) {
            if (it == st || last[it][0] == st)continue;
            if (res[it - 1] == -1 && it != st)res[it - 1] = val + 1;
            if (last[it][0] == -1) {
                last[it][0] = st;
                q.push({st, {it, val + 1}});
            }
            else if (last[it][1] == -1 && st != last[it][0]) {
                last[it][1] = st;
                q.push({st, {it, val + 1}});
            }
        }
    }
    for (int i = 0; i < n; i++) {
        cout << res[i] << " ";
    }
    cout << endl;
}
