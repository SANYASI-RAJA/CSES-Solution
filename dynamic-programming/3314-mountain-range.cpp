// Problem: Mountain Range
// Link: https://cses.fi/problemset/task/3314
// Topic: Dynamic Programming

#include <bits/stdc++.h>
using namespace std;

class SGTree {
    vector<int> seg;
public:
    SGTree(int n) { seg.assign(4 * n, 0); }
    void build(int ind, int low, int high, const vector<int>& a) {
        if (low == high) { seg[ind] = a[low]; return; }
        int mid = (low + high) >> 1;
        build(ind * 2 + 1, low, mid, a);
        build(ind * 2 + 2, mid + 1, high, a);
        seg[ind] = max(seg[ind * 2 + 1], seg[ind * 2 + 2]);
    }
    int query(int ind, int low, int high, int l, int r) {
        if (r < low || high < l) return 0;
        if (l <= low && high <= r) return seg[ind];
        int mid = (low + high) >> 1;
        return max(query(ind * 2 + 1, low, mid, l, r),
                   query(ind * 2 + 2, mid + 1, high, l, r));
    }
    void update(int ind, int low, int high, int pos, int val) {
        if (low == high) { seg[ind] = val; return; }
        int mid = (low + high) >> 1;
        if (pos <= mid) update(ind * 2 + 1, low, mid, pos, val);
        else update(ind * 2 + 2, mid + 1, high, pos, val);
        seg[ind] = max(seg[ind * 2 + 1], seg[ind * 2 + 2]);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> h(n);
    for (int i = 0; i < n; ++i) cin >> h[i];

    vector<int> L(n), R(n), st;
    for (int i = 0; i < n; ++i) {
        while (!st.empty() && h[st.back()] <= h[i]) st.pop_back();
        L[i] = st.empty() ? -1 : st.back();
        st.push_back(i);
    }
    st.clear();
    for (int i = n - 1; i >= 0; --i) {
        while (!st.empty() && h[st.back()] <= h[i]) st.pop_back();
        R[i] = st.empty() ? n : st.back();
        st.push_back(i);
    }

    vector<pair<long long, int>> ord(n);
    for (int i = 0; i < n; ++i) ord[i] = {h[i], i};
    sort(ord.begin(), ord.end());

    vector<int> dp(n, 0), base(n, 0);
    SGTree seg(n);
    seg.build(0, 0, n - 1, base);

    for (int idx = 0; idx < n; ) {
        int j = idx;
        while (j < n && ord[j].first == ord[idx].first) ++j;

        for (int k = idx; k < j; ++k) {
            int i = ord[k].second;
            int best = 0;
            if (L[i] + 1 <= i - 1) best = max(best, seg.query(0, 0, n - 1, L[i] + 1, i - 1));
            if (i + 1 <= R[i] - 1) best = max(best, seg.query(0, 0, n - 1, i + 1, R[i] - 1));
            dp[i] = best + 1;
        }
        for (int k = idx; k < j; ++k) {
            int i = ord[k].second;
            seg.update(0, 0, n - 1, i, dp[i]);
        }
        idx = j;
    }

    cout << *max_element(dp.begin(), dp.end()) << '\n';
    return 0;
}
