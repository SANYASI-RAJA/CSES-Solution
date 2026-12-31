// Problem: Hamiltonian Flights
// Link: https://cses.fi/problemset/task/1690
// Topic: Graph Algorithms

#include <bits/stdc++.h>
using namespace std;
const int N = 21;
const int M = 1e9 + 7;
vector<int>adj[N];
int dp[1 << N][N];

int dfs(int mask, int u) {
  if (u == 0) {
    if (mask == 1)return 1;
    return 0;
  }
  if (!(mask & (1 << u)))return 0;
  if (dp[mask][u] != -1)return dp[mask][u];
  int mask1 = mask ^ (1 << u);
  int res = 0;
  for (auto it : adj[u]) {
    res = (res + dfs(mask1, it)) % M;
  }
  return dp[mask][u] = res;
}

signed main() {

  int n, m; cin >> n >> m;
  vector<int>in(n + 1), out(n + 1);
  for (int i = 0; i < m; ++i)
  {
    int a, b; cin >> a >> b;
    a--;
    b--;
    adj[b].push_back(a);
  }
  memset(dp, -1, sizeof(dp));
  cout << dfs((1 << n) - 1, n - 1);

}
