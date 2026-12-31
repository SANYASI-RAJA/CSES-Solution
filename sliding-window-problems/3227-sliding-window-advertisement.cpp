// Problem: Sliding Window Advertisement
// Link: https://cses.fi/problemset/task/3227
// Topic: Sliding Window Problems

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Line { ll m, b; ll get(ll x) const { return m * x + b; } };
struct LiChao {
    int n;
    vector<Line> st;
    LiChao(int _n): n(_n), st(4 * _n, {0, LLONG_MIN}) {}
    void addLine(Line nw, int p, int l, int r) {
        int m = (l + r) >> 1;
        bool lef = nw.get(l) > st[p].get(l);
        bool mid = nw.get(m) > st[p].get(m);
        if (mid) swap(nw, st[p]);
        if (l == r) return;
        if (lef != mid) addLine(nw, 2 * p + 1, l, m);
        else addLine(nw, 2 * p + 2, m + 1, r);
    }
    void addSegment(Line nw, int L, int R, int p, int l, int r) {
        if (R < l || r < L) return;
        if (L <= l && r <= R) { addLine(nw, p, l, r); return; }
        int m = (l + r) >> 1;
        addSegment(nw, L, R, 2 * p + 1, l, m);
        addSegment(nw, L, R, 2 * p + 2, m + 1, r);
    }
    ll query(int x, int p, int l, int r) const {
        ll res = st[p].get(x);
        if (l == r) return res;
        int m = (l + r) >> 1;
        if (x <= m) return max(res, query(x, 2 * p + 1, l, m));
        return max(res, query(x, 2 * p + 2, m + 1, r));
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<ll> h(n);
    for (int i = 0; i < n; i++) cin >> h[i];
    vector<int> L(n), R(n);
    stack<int> st;
    for (int i = 0; i < n; i++) {
        while (!st.empty() && h[st.top()] >= h[i]) st.pop();
        L[i] = st.empty() ? -1 : st.top();
        st.push(i);
    }
    while (!st.empty()) st.pop();
    for (int i = n - 1; i >= 0; i--) {
        while (!st.empty() && h[st.top()] >= h[i]) st.pop();
        R[i] = st.empty() ? n : st.top();
        st.push(i);
    }
    int W = n - k + 1;
    LiChao lc(W);
    for (int i = 0; i < n; i++) {
        int A = L[i] + 1;
        int B = R[i] - 1;
        int lo = max(0, A - k + 1);
        int hi = min(W - 1, B);
        if (lo > hi) continue;
        int p = B - k + 1;
        ll ht = h[i];
        if (p < A) {
            if (lo <= p) lc.addSegment({ht, ht * (k - A)}, lo, p, 0, 0, W - 1);
            int cL = max(lo, p + 1);
            int cR = min(hi, A);
            if (cL <= cR) lc.addSegment({0, ht * (B - A + 1)}, cL, cR, 0, 0, W - 1);
            int fL = max(lo, A);
            if (fL <= hi) lc.addSegment({ -ht, ht * (B + 1)}, fL, hi, 0, 0, W - 1);
        } else {
            if (lo <= A) lc.addSegment({ht, ht * (k - A)}, lo, min(A, hi), 0, 0, W - 1);
            int cL = max(lo, A);
            int cR = min(hi, p);
            if (cL <= cR) lc.addSegment({0, ht * k}, cL, cR, 0, 0, W - 1);
            int fL = max(lo, p + 1);
            if (fL <= hi) lc.addSegment({ -ht, ht * (B + 1)}, fL, hi, 0, 0, W - 1);
        }
    }
    for (int s = 0; s < W; s++) {
        ll ans = lc.query(s, 0, 0, W - 1);
        if (ans < 0) ans = 0;
        cout << ans << (s + 1 < W ? ' ' : '\n');
    }
    return 0;
}
