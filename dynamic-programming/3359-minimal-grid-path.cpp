// Problem: Minimal Grid Path
// Link: https://cses.fi/problemset/task/3359
// Topic: Dynamic Programming

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    vector<string> g(n);
    for (int i = 0; i < n; ++i) cin >> g[i];

    string res;
    res.reserve(2 * n - 1);
    res.push_back(g[0][0]);

    vector<vector<char>> vis(n, vector<char>(n, 0));
    vis[0][0] = 1;

    vector<pair<int, int>> cur{{0, 0}}, nxt;
    int steps = 2 * n - 2;

    for (int s = 0; s < steps; ++s) {
        char best = 'Z' + 1;
        for (auto [r, c] : cur) {
            if (r + 1 < n) best = min(best, g[r + 1][c]);
            if (c + 1 < n) best = min(best, g[r][c + 1]);
        }
        for (auto [r, c] : cur) {
            if (r + 1 < n && !vis[r + 1][c] && g[r + 1][c] == best) {
                vis[r + 1][c] = 1;
                nxt.push_back({r + 1, c});
            }
            if (c + 1 < n && !vis[r][c + 1] && g[r][c + 1] == best) {
                vis[r][c + 1] = 1;
                nxt.push_back({r, c + 1});
            }
        }
        cur.swap(nxt);
        nxt.clear();
        res.push_back(best);
    }

    cout << res << '\n';
    return 0;
}
