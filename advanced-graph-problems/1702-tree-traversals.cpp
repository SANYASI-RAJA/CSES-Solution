// Problem: Tree Traversals
// Link: https://cses.fi/problemset/task/1702
// Topic: Advanced Graph Problems

#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 1e5 + 5;
int ind[N], L[N], R[N], res[N];
int cnt = 0;

int solve(int l1, int r1, int l2, int r2, vector<int>&pre, vector<int>&in) {
    if (l1 > r1 || l2 > r2)return 0;
    int cur = pre[l1];
    int m = ind[cur];
    int len = m - l2;
    L[cur] = solve(l1 + 1, l1 + len, l2, m - 1, pre, in);
    R[cur] = solve(l1 + len + 1, r1, m + 1, r2, pre, in);
    return cur;
}

void dfs(int u) {
    if (L[u])dfs(L[u]);
    if (R[u])dfs(R[u]);
    res[cnt++] = u;
}

signed main() {
    int n; cin >> n;
    vector<int>pre(n), in(n);
    for (int i = 0; i < n; i++) {
        cin >> pre[i];
    }
    for (int i = 0; i < n; ++i)
    {
        cin >> in[i];
        ind[in[i]] = i;
    }

    int root = solve(0, n - 1, 0, n - 1, pre, in);
    dfs(root);
    for (int i = 0; i < n; ++i)
    {
        cout << res[i] << " ";
    }
    cout << endl;
}
