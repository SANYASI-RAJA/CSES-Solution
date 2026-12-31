// Problem: Distinct Values Queries II
// Link: https://cses.fi/problemset/task/3356
// Topic: Range Queries

#include <bits/stdc++.h>
using namespace std;

class SGTree {
    vector<int> seg;
    int n;
public:
    SGTree(int _n) : n(_n) {
        seg.assign(4 * n, INT_MAX);
    }
    void build(int idx, int left, int right, const vector<int>& arr) {
        if (left == right) {
            seg[idx] = arr[left];
            return;
        }
        int mid = (left + right) / 2;
        build(2 * idx + 1, left, mid, arr);
        build(2 * idx + 2, mid + 1, right, arr);
        seg[idx] = min(seg[2 * idx + 1], seg[2 * idx + 2]);
    }
    int query(int idx, int left, int right, int ql, int qr) {
        if (qr < left) return INT_MAX;
        if (right < ql) return INT_MAX;
        if (ql <= left && right <= qr) return seg[idx];
        int mid = (left + right) / 2;
        int leftMin  = query(2 * idx + 1, left, mid, ql, qr);
        int rightMin = query(2 * idx + 2, mid + 1, right, ql, qr);
        return min(leftMin, rightMin);
    }
    void update(int idx, int left, int right, int pos, int value) {
        if (left == right) {
            seg[idx] = value;
            return;
        }
        int mid = (left + right) / 2;
        if (pos <= mid)
            update(2 * idx + 1, left, mid, pos, value);
        else
            update(2 * idx + 2, mid + 1, right, pos, value);
        seg[idx] = min(seg[2 * idx + 1], seg[2 * idx + 2]);
    }
    void build(const vector<int>& arr) { build(0, 0, n - 1, arr); }
    int query(int l, int r)           { return query(0, 0, n - 1, l, r); }
    void update(int pos, int value)   { update(0, 0, n - 1, pos, value); }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> x(n), nxt(n);
    for (int i = 0; i < n; i++)
        cin >> x[i];

    unordered_map<int, set<int>> positions;
    positions.reserve(n * 2);
    for (int i = 0; i < n; i++)
        positions[x[i]].insert(i);

    for (auto& kv : positions) {
        auto& s = kv.second;
        for (auto it = s.begin(); it != s.end(); ++it) {
            auto cur = it;
            auto nextIt = next(it);
            if (nextIt == s.end())
                nxt[*cur] = n;
            else
                nxt[*cur] = *nextIt;
        }
    }

    SGTree st(n);
    st.build(nxt);

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int k, u;
            cin >> k >> u;
            k--;
            int oldVal = x[k];
            auto& oldSet = positions[oldVal];

            {
                auto it = oldSet.find(k);
                auto prevIt = it;
                if (prevIt != oldSet.begin()) {
                    --prevIt;
                    int prevPos = *prevIt;
                    auto nextIt = next(it);
                    int newNext = (nextIt == oldSet.end() ? n : *nextIt);
                    nxt[prevPos] = newNext;
                    st.update(prevPos, newNext);
                }
                oldSet.erase(it);
                nxt[k] = n;
                st.update(k, n);
            }

            auto& newSet = positions[u];
            newSet.insert(k);
            {
                auto it = newSet.find(k);
                auto prevIt = it;
                if (prevIt != newSet.begin()) {
                    --prevIt;
                    int prevPos = *prevIt;
                    nxt[prevPos] = k;
                    st.update(prevPos, k);
                }
                auto nextIt = next(it);
                int newNext = (nextIt == newSet.end() ? n : *nextIt);
                nxt[k] = newNext;
                st.update(k, newNext);
            }
            x[k] = u;
        }
        else {
            int a, b;
            cin >> a >> b;
            a--; b--;
            int mn = st.query(a, b);
            if (mn > b)
                cout << "YES" << endl;
            else
                cout << "NO" << endl;
        }
    }
    return 0;
}
