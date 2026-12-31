// Problem: Polynomial Queries
// Link: https://cses.fi/problemset/task/1736
// Topic: Range Queries

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Node {
    ll sum = 0;
    ll add0 = 0;
    ll add1 = 0;
};

static vector<Node> seg;
int N;

void build_single(int pos, ll val, int idx, int l, int r) {
    if (l == r) {
        if (l == pos) seg[idx].sum = val;
        return;
    }
    int m = (l + r) >> 1;
    if (pos <= m) build_single(pos, val, idx * 2,     l,  m);
    else          build_single(pos, val, idx * 2 + 1, m + 1, r);
    seg[idx].sum = seg[idx * 2].sum + seg[idx * 2 + 1].sum;
}

void apply_node(int idx, int l, int r, ll start, ll diff) {
    int len = r - l + 1;
    seg[idx].sum  += start * len + diff * (ll(len) * (len - 1) / 2);
    seg[idx].add0 += start;
    seg[idx].add1 += diff;
}

void push_down(int idx, int l, int r) {
    ll a0 = seg[idx].add0;
    ll a1 = seg[idx].add1;
    if (!a0 && !a1) return;
    int m = (l + r) >> 1;
    apply_node(idx * 2, l, m, a0, a1);
    apply_node(idx * 2 + 1, m + 1, r, a0 + a1 * (m - l + 1), a1);
    seg[idx].add0 = seg[idx].add1 = 0;
}

void update_range(int ql, int qr, int idx, int l, int r) {
    if (qr < l || r < ql) return;
    if (ql <= l && r <= qr) {
        ll start = 1 + (l - ql);
        apply_node(idx, l, r, start, 1);
        return;
    }
    push_down(idx, l, r);
    int m = (l + r) >> 1;
    update_range(ql, qr, idx * 2,     l,  m);
    update_range(ql, qr, idx * 2 + 1, m + 1, r);
    seg[idx].sum = seg[idx * 2].sum + seg[idx * 2 + 1].sum;
}

ll query_range(int ql, int qr, int idx, int l, int r) {
    if (qr < l || r < ql) return 0;
    if (ql <= l && r <= qr) return seg[idx].sum;
    push_down(idx, l, r);
    int m = (l + r) >> 1;
    return query_range(ql, qr, idx * 2, l,  m)
           + query_range(ql, qr, idx * 2 + 1, m + 1, r);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    int sz = 1;
    while (sz < n) sz <<= 1;
    N = sz;
    seg.assign(4 * N, Node{});

    for (int i = 0; i < n; i++) {
        ll v;
        cin >> v;
        build_single(i, v, 1, 0, N - 1);
    }

    while (q--) {
        int type, a, b;
        cin >> type >> a >> b;
        --a; --b;
        if (type == 1) {
            update_range(a, b, 1, 0, N - 1);
        } else {
            cout << query_range(a, b, 1, 0, N - 1) << "\n";
        }
    }

    return 0;
}
