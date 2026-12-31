// Problem: Distinct Values Subsequences
// Link: https://cses.fi/problemset/task/3421
// Topic: Sorting and Searching

#include <bits/stdc++.h>
using namespace std;
#define int long long
const int MOD = 1e9 + 7;

signed main() {
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 0; i < n; ++i) cin >> a[i];

    int res = 0;
    map<int, int>mp;
    for (int i = 0; i < n; ++i)
    {
        mp[a[i]]++;
    }
    int prev = 1;
    for (auto it : mp) {
        res += (prev * it.second);
        prev = prev * (it.second + 1);
        res %= MOD;
        prev %= MOD;
    }
    cout << res << endl;
    return 0;
}
