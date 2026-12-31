// Problem: Course Schedule II
// Link: https://cses.fi/problemset/task/1757
// Topic: Advanced Graph Problems

#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
    int n, m; cin >> n >> m;
    vector<int>adj[n + 1];
    vector<int>in(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b; cin >> a >> b;
        adj[b].push_back(a);
        in[a]++;
    }
    priority_queue<int>q;
    for (int i = 1; i <= n; ++i)
    {
        if (in[i] == 0)q.push(i);
    }
    int ind = n;
    vector<int>res(n + 1);
    while (!q.empty()) {
        int cur = q.top();
        q.pop();
        res[ind--] = cur;
        for (auto it : adj[cur]) {
            in[it]--;
            if (in[it] == 0)q.push(it);
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        cout << res[i] << " ";
    }
    cout << endl;
}
