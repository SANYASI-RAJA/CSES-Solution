// Problem: Range Interval Queries
// Link: https://cses.fi/problemset/task/3163
// Topic: Range Queries

#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    int n;
    vector<int> f;
    Fenwick(int _n): n(_n), f(n + 1, 0) {}
    void add(int i, int v) { for (; i <= n; i += i & -i) f[i] += v; }
    int sum(int i) { int s = 0; for (; i > 0; i -= i & -i) s += f[i]; return s; }
    int rangeSum(int l, int r) { return sum(r) - sum(l - 1); }
};

struct Event {
    int value, left, right, qi, sgn;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<pair<int, int>> elems(n);
    for (int i = 0; i < n; i++) {
        cin >> elems[i].first;
        elems[i].second = i + 1;
    }
    sort(elems.begin(), elems.end(),
    [&](auto & A, auto & B) { return A.first < B.first; });

    vector<Event> ev;
    ev.reserve(2 * q);
    for (int i = 0; i < q; i++) {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        ev.push_back({d,   a, b, i, +1});
        ev.push_back({c - 1, a, b, i, -1});
    }
    sort(ev.begin(), ev.end(),
    [&](auto & A, auto & B) { return A.value < B.value; });

    Fenwick bit(n);
    vector<long long> ans(q, 0);
    int j = 0;
    for (auto &e : ev) {
        while (j < n && elems[j].first <= e.value) {
            bit.add(elems[j].second, 1);
            ++j;
        }
        int cnt = bit.rangeSum(e.left, e.right);
        ans[e.qi] += (long long)e.sgn * cnt;
    }

    for (long long x : ans)
        cout << x << "\n";
    return 0;
}
