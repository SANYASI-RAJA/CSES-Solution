// Problem: Subarray Sum Queries II
// Link: https://cses.fi/problemset/task/3226
// Topic: Range Queries

#include <bits/stdc++.h>
using namespace std;

struct Node {
    long long sum, pref, suf, best;
};

struct SegTree {
    int n;
    vector<Node> st;
    SegTree(int _n): n(_n), st(4 * n) {}

    Node merge(const Node &L, const Node &R) {
        Node res;
        res.sum  = L.sum + R.sum;
        res.pref = max(L.pref, L.sum + R.pref);
        res.suf  = max(R.suf, R.sum + L.suf);
        res.best = max({L.best, R.best, L.suf + R.pref});
        return res;
    }

    void build(int p, int l, int r, const vector<long long> &a) {
        if (l == r) {
            long long v = a[l];
            st[p] = {v, max(0LL, v), max(0LL, v), max(0LL, v)};
            return;
        }
        int m = (l + r) >> 1;
        build(2 * p,   l,   m, a);
        build(2 * p + 1, m + 1, r, a);
        st[p] = merge(st[2 * p], st[2 * p + 1]);
    }

    Node query(int p, int l, int r, int i, int j) {
        if (i > r || j < l)
            return {0, 0, 0, 0};
        if (i <= l && r <= j)
            return st[p];
        int m = (l + r) >> 1;
        Node L = query(2 * p,   l,   m, i, j);
        Node R = query(2 * p + 1, m + 1, r, i, j);
        return merge(L, R);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n, q;
    cin >> n >> q;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    SegTree st(n);
    st.build(1, 0, n - 1, a);

    while (q--) {
        int l, r;
        cin >> l >> r;
        --l; --r;
        auto ans = st.query(1, 0, n - 1, l, r).best;
        cout << ans << "\n";
    }
    return 0;
}
