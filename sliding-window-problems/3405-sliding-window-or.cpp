// Problem: Sliding Window Or
// Link: https://cses.fi/problemset/task/3405
// Topic: Sliding Window Problems

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k, x, a, b, c;
    cin >> n >> k >> x >> a >> b >> c;

    vector<pair<int, int>> in, out;
    in.reserve(k);
    out.reserve(k);

    int val = x;
    int ans = 0;

    for (int i = 1; i <= n; ++i) {
        if (i > 1) val = int((1LL * a * val + b) % c);

        int agg_in = in.empty() ? val : (in.back().second | val);
        in.emplace_back(val, agg_in);

        if (i > k) {
            if (out.empty()) {
                while (!in.empty()) {
                    auto [v, _] = in.back();
                    in.pop_back();
                    int agg_out = out.empty() ? v : (out.back().second | v);
                    out.emplace_back(v, agg_out);
                }
            }
            out.pop_back();
        }

        if (i >= k) {
            int window_or = 0;
            if (!in.empty()) window_or |= in.back().second;
            if (!out.empty()) window_or |= out.back().second;
            ans ^= window_or;
        }
    }

    cout << ans;
    return 0;
}
