// Problem: Dice Combinations
// Link: https://cses.fi/problemset/task/1633
// Topic: Dynamic Programming

#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 1e6 + 2;
signed main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int n; cin >> n;
  vector<int>dp(N);
  dp[1] = 1;
  int M = 1e9 + 7;
  int sm = 1;
  for (int i = 2; i <= 6; ++i)
  {
    dp[i] = dp[i - 1] * 2;
    sm += dp[i];
    sm %= M;
  }
  for (int i = 7; i <= n; ++i)
  {
    dp[i] = sm;
    sm = 2 * sm - dp[i - 6];
    sm += M;
    dp[i] %= M;
    sm %= M;
  }
  cout << dp[n] << endl;

}
