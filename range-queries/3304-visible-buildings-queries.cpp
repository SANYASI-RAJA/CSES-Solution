// Problem: Visible Buildings Queries
// Link: https://cses.fi/problemset/task/3304
// Topic: Range Queries

#include <bits/stdc++.h>
using namespace std;

struct BIT {
    int n; vector<int> bit;
    BIT(int n): n(n), bit(n + 1, 0) {}
    void add(int idx, int delta) { for (; idx <= n; idx += idx & -idx) bit[idx] += delta; }
    int sum(int idx) { int s = 0; for (; idx; idx -= idx & -idx) s += bit[idx]; return s; }
};

struct Query {int a, b, id;};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q; if (!(cin >> n >> q)) return 0;
    vector<long long> h(n + 1);
    for (int i = 1; i <= n; ++i) cin >> h[i];

    vector<Query> qs(q);
    for (int i = 0; i < q; ++i) {
        cin >> qs[i].a >> qs[i].b; qs[i].id = i;
    }
    sort(qs.begin(), qs.end(), [](auto & x, auto & y) {return x.a > y.a;}); // desc by a

    BIT bit(n);
    vector<int> st;            // indices of visible buildings
    vector<int> ans(q);
    int cur = n + 1;           // sweep pointer (exclusive)

    for (auto &qq : qs) {
        while (cur > qq.a) {
            --cur;
            long long ht = h[cur];
            while (!st.empty() && h[st.back()] <= ht) {
                bit.add(st.back(), -1);     // no longer visible
                st.pop_back();
            }
            st.push_back(cur);
            bit.add(cur, +1);               // cur becomes visible
        }
        ans[qq.id] = bit.sum(qq.b);         // visible in [cur…qq.b]
    }

    for (int x : ans) cout << x << "\n";
    return 0;
}
