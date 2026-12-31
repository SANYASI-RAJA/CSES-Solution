// Problem: Sliding Window Inversions
// Link: https://cses.fi/problemset/task/3223
// Topic: Sliding Window Problems

#include <bits/stdc++.h>
using namespace std;

class SGTree {
    vector<int> seg;
public:
    SGTree(int n) {
        seg.resize(4 * n);
    }
    int query(int ind, int low, int high, int l, int r) {
        if (r < low || high < l) return 0;
        if (l <= low && high <= r) return seg[ind];
        int mid = (low + high) >> 1;
        return query(2 * ind + 1, low, mid, l, r) + query(2 * ind + 2, mid + 1, high, l, r);
    }
    void update(int ind, int low, int high, int i, int val) {
        if (low == high) {
            seg[ind] += val;
            return;
        }
        int mid = (low + high) >> 1;
        if (i <= mid)
            update(2 * ind + 1, low, mid, i, val);
        else
            update(2 * ind + 2, mid + 1, high, i, val);
        seg[ind] = seg[2 * ind + 1] + seg[2 * ind + 2];
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> a(n), comp(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        comp[i] = a[i];
    }

    sort(comp.begin(), comp.end());
    comp.erase(unique(comp.begin(), comp.end()), comp.end());
    int sz = comp.size();
    for (int i = 0; i < n; i++) {
        a[i] = lower_bound(comp.begin(), comp.end(), a[i]) - comp.begin();
    }

    SGTree tree(sz);
    long long inv = 0;
    vector<long long> res;

    for (int i = 0; i < k; i++) {
        inv += tree.query(0, 0, sz - 1, a[i] + 1, sz - 1);
        tree.update(0, 0, sz - 1, a[i], 1);
    }
    res.push_back(inv);

    for (int i = k; i < n; i++) {
        int y = a[i - k];
        inv -= tree.query(0, 0, sz - 1, 0, y - 1);
        tree.update(0, 0, sz - 1, y, -1);

        int x = a[i];
        inv += tree.query(0, 0, sz - 1, x + 1, sz - 1);
        tree.update(0, 0, sz - 1, x, 1);

        res.push_back(inv);
    }

    for (auto v : res) {
        cout << v << ' ';
    }
    cout << endl;

    return 0;
}
