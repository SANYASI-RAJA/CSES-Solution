// Problem: Inverse Inversions
// Link: https://cses.fi/problemset/task/2214
// Topic: Construction Problems

#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main() {
    int n, k; cin >> n >> k;
    vector<int>v(n + 1);
    int tot = k;
    int cnt = 0;
    int ind = 1;
    for (int i = n - 1; i >= 1; i--) {
        if (tot >= i) {
            tot -= i;
            cnt++;
            v[ind++] = i + 1;
        }
        else break;
    }
    int val = n - cnt;
    v[n - tot ] = val;
    int st = 1;
    for (int i = 1; i <= n; i++) {
        if (v[i] == 0)v[i] = st++;
    }
    for (int i = 1; i <= n; i++) {
        cout << v[i] << " ";
    }
    cout << endl;
}
