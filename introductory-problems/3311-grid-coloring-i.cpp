// Problem: Grid Coloring I
// Link: https://cses.fi/problemset/task/3311
// Topic: Introductory Problems

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<string> G(n);
    for (int i = 0; i < n; i++)
        cin >> G[i];

    vector<string> out(n, string(m, 'A'));
    const string C = "ABCD";

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            for (char c : C) {
                if (c == G[i][j]) continue;
                if (j > 0 && c == out[i][j - 1]) continue;
                if (i > 0 && c == out[i - 1][j]) continue;
                out[i][j] = c;
                break;
            }
        }
    }

    for (int i = 0; i < n; i++) {
        cout << out[i] << "\n";
    }
    return 0;
}
