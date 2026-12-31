// Problem: Sliding Window Mex
// Link: https://cses.fi/problemset/task/3219
// Topic: Sliding Window Problems

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k; cin >> n >> k;
    vector<int>a(n);
    for (int&i : a)cin >> i;

    vector<int> cnt(k + 1, 0);
    multiset<int> miss;
    for (int i = 0; i <= k; i++) miss.insert(i);

    auto add = [&](int v) {
        if (v <= k) {
            if (cnt[v] == 0) miss.erase(miss.find(v));
            ++cnt[v];
        }
    };
    auto rem = [&](int v) {
        if (v <= k) {
            --cnt[v];
            if (cnt[v] == 0) miss.insert(v);
        }
    };

    for (int i = 0; i < k; i++) add(a[i]);
    vector<int> ans; ans.reserve(n - k + 1);
    ans.push_back(*miss.begin());

    for (int i = k; i < n; i++) {
        rem(a[i - k]);
        add(a[i]);
        ans.push_back(*miss.begin());
    }

    for (size_t i = 0; i < ans.size(); ++i) {
        cout << ans[i] << " ";
    }
    cout << '\n';
    return 0;
}
