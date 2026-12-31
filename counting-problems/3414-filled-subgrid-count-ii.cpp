// Problem: Filled Subgrid Count II
// Link: https://cses.fi/problemset/task/3414
// Topic: Counting Problems

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    if (!(cin >> n >> k)) return 0;
    vector<string> g(n);
    for (auto &s : g) cin >> s;

    vector<long long> ans(k, 0);
    vector<int> height(n, 0);
    vector<pair<int, int>> st;          // (minHeight, width)

    for (int r = 0; r < n; ++r) {
        char prev = 0;                  // letter of current horizontal block
        st.clear();
        long long segSum = 0;

        for (int j = 0; j < n; ++j) {
            char c = g[r][j];
            height[j] = (r && g[r - 1][j] == c) ? height[j] + 1 : 1;

            if (c != prev) {            // new block → reset
                st.clear();
                segSum = 0;
                prev = c;
            }

            int width = 1;
            while (!st.empty() && st.back().first >= height[j]) {
                segSum -= 1LL * st.back().first * st.back().second;
                width   += st.back().second;
                st.pop_back();
            }
            st.emplace_back(height[j], width);
            segSum += 1LL * height[j] * width;
            ans[c - 'A'] += segSum;
        }
    }

    for (int i = 0; i < k; ++i) cout << ans[i] << '\n';
    return 0;
}
