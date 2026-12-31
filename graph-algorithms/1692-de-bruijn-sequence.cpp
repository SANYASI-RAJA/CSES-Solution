// Problem: De Bruijn Sequence
// Link: https://cses.fi/problemset/task/1692
// Topic: Graph Algorithms

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    if (n == 1) {
        cout << "01\n";
        return 0;
    }

    int m = 1 << (n - 1);
    vector<vector<int>> g(m);
    vector<int> in(m, 0), out(m, 0);

    for (int i = 0; i < m; i++) {
        int next0 = (i << 1) & (m - 1);
        int next1 = ((i << 1) | 1) & (m - 1);
        g[i].push_back(next0);
        g[i].push_back(next1);
        out[i] = 2;
        in[next0]++;
        in[next1]++;
    }

    vector<int> path;
    stack<int> stk;
    stk.push(0);

    while (!stk.empty()) {
        int v = stk.top();
        if (out[v] > 0) {
            out[v]--;
            int next = g[v][out[v]];
            stk.push(next);
        } else {
            path.push_back(v);
            stk.pop();
        }
    }

    reverse(path.begin(), path.end());

    string result;
    for (int i = 0; i < n - 1; i++) {
        result += '0';
    }

    for (int i = 1; i < path.size(); i++) {
        int prev = path[i - 1];
        int curr = path[i];
        if (g[prev][1] == curr) {
            result += '1';
        } else {
            result += '0';
        }
    }

    cout << result << '\n';
    return 0;
}
