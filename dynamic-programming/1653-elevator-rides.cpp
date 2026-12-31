// Problem: Elevator Rides
// Link: https://cses.fi/problemset/task/1653
// Topic: Dynamic Programming

#include<bits/stdc++.h>
using namespace std;

#define int long long


signed main() {
    int n, x; cin >> n >> x;
    vector<int>v(n);
    for (int i = 0; i < n; ++i)
    {
        cin >> v[i];
    }


    vector<pair<int, int>>dp(1 << n);
    // dp[] ={number of elevator ride, weight of last ride}
    dp[0] = {1, 0};
    for (int i = 1; i < (1 << n); i++) {
        dp[i] = {21, 0};
        for (int j = 0; j < n; j++) {
            if (i & (1 << j)) {
                auto [ride, last] = dp[i ^ (1 << j)];
                if (last + v[j] <= x) {
                    last += v[j];
                }
                else {
                    ride++;
                    last = min(last, v[j]);
                }
                dp[i] = min(dp[i], {ride, last});
            }
        }
    }
    cout << dp[(1 << n) - 1].first << endl;

}
