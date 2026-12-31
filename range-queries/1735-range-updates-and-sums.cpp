// Problem: Range Updates and Sums
// Link: https://cses.fi/problemset/task/1735
// Topic: Range Queries

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Lazy_ST {
    int n;
    vector<ll> seg, lazyAdd, lazyAssign;
    vector<bool> hasAssign;
    Lazy_ST(int _n): n(_n), seg(4 * n), lazyAdd(4 * n), lazyAssign(4 * n), hasAssign(4 * n) {}
    void build(int ind, int low, int high, const vector<int>& arr) {
        if (low == high) {
            seg[ind] = arr[low];
            return;
        }
        int mid = (low + high) >> 1;
        build(2 * ind + 1, low, mid, arr);
        build(2 * ind + 2, mid + 1, high, arr);
        seg[ind] = seg[2 * ind + 1] + seg[2 * ind + 2];
    }
    void push(int ind, int low, int high) {
        if (hasAssign[ind]) {
            ll v = lazyAssign[ind];
            int mid = (low + high) >> 1;
            seg[2 * ind + 1] = v * (mid - low + 1);
            lazyAssign[2 * ind + 1] = v;
            lazyAdd[2 * ind + 1] = 0;
            hasAssign[2 * ind + 1] = true;
            seg[2 * ind + 2] = v * (high - mid);
            lazyAssign[2 * ind + 2] = v;
            lazyAdd[2 * ind + 2] = 0;
            hasAssign[2 * ind + 2] = true;
            hasAssign[ind] = false;
        }
        if (lazyAdd[ind]) {
            ll v = lazyAdd[ind];
            int mid = (low + high) >> 1;
            seg[2 * ind + 1] += v * (mid - low + 1);
            if (hasAssign[2 * ind + 1]) lazyAssign[2 * ind + 1] += v;
            else lazyAdd[2 * ind + 1] += v;
            seg[2 * ind + 2] += v * (high - mid);
            if (hasAssign[2 * ind + 2]) lazyAssign[2 * ind + 2] += v;
            else lazyAdd[2 * ind + 2] += v;
            lazyAdd[ind] = 0;
        }
    }
    void updateAdd(int ind, int low, int high, int l, int r, int v) {
        if (r < low || high < l) return;
        if (l <= low && high <= r) {
            seg[ind] += (ll)v * (high - low + 1);
            if (hasAssign[ind]) lazyAssign[ind] += v;
            else lazyAdd[ind] += v;
            return;
        }
        push(ind, low, high);
        int mid = (low + high) >> 1;
        updateAdd(2 * ind + 1, low, mid, l, r, v);
        updateAdd(2 * ind + 2, mid + 1, high, l, r, v);
        seg[ind] = seg[2 * ind + 1] + seg[2 * ind + 2];
    }
    void updateAssign(int ind, int low, int high, int l, int r, int v) {
        if (r < low || high < l) return;
        if (l <= low && high <= r) {
            seg[ind] = (ll)v * (high - low + 1);
            hasAssign[ind] = true;
            lazyAssign[ind] = v;
            lazyAdd[ind] = 0;
            return;
        }
        push(ind, low, high);
        int mid = (low + high) >> 1;
        updateAssign(2 * ind + 1, low, mid, l, r, v);
        updateAssign(2 * ind + 2, mid + 1, high, l, r, v);
        seg[ind] = seg[2 * ind + 1] + seg[2 * ind + 2];
    }
    ll query(int ind, int low, int high, int l, int r) {
        if (r < low || high < l) return 0;
        if (l <= low && high <= r) return seg[ind];
        push(ind, low, high);
        int mid = (low + high) >> 1;
        return query(2 * ind + 1, low, mid, l, r) + query(2 * ind + 2, mid + 1, high, l, r);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int>a(n);
    for (int i = 0; i < n; i++)cin >> a[i];
    Lazy_ST st(n);
    st.build(1, 0, n - 1, a);
    while (q--) {
        int t, l, r, x;
        cin >> t >> l >> r;
        l--, r--;
        if (t == 1) {
            cin >> x;
            st.updateAdd(1, 0, n - 1, l, r, x);
        } else if (t == 2) {
            cin >> x;
            st.updateAssign(1, 0, n - 1, l, r, x);
        } else {
            cout << st.query(1, 0, n - 1, l, r) << "\n";
        }
    }
    return 0;
}
