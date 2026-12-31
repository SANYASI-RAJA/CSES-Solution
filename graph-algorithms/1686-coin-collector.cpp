// Problem: Coin Collector
// Link: https://cses.fi/problemset/task/1686
// Topic: Graph Algorithms

#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 1e5 + 10;
vector<int>adj[N], adjr[N], scc[N], ord, comp;
bool vis[N];
int n, m, k, grp[N], coin[N], tot[N], dp[N];

void dfs1(int u) {
  vis[u] = true;
  for (auto it : adj[u]) {
    if (!vis[it]) {
      dfs1(it);
    }
  }
  ord.push_back(u);
}

void dfs2(int u) {
  vis[u] = true;
  comp.push_back(u);
  for (auto it : adjr[u]) {
    if (!vis[it]) {
      dfs2(it);
    }
  }
}

void dfs3(int u) {
  vis[u] = true;
  dp[u] = tot[u];
  for (auto it : scc[u]) {
    if (!vis[it]) {
      dfs3(it);
    }
    dp[u] = max(dp[u], dp[it] + tot[u]);
  }
}


signed main() {

  cin >> n >> m;
  for (int i = 1; i <= n; ++i)
  {
    cin >> coin[i];
  }
  for (int i = 0; i < m; ++i)
  {
    int a, b; cin >> a >> b;
    adj[a].push_back(b);
    adjr[b].push_back(a);
  }

  for (int i = 1; i <= n; ++i)
  {
    if (!vis[i])dfs1(i);
  }

  reverse(ord.begin(), ord.end());
  fill(vis + 1, vis + n + 1, false);
  for (auto it : ord) {
    if (!vis[it]) {
      dfs2(it);
      k++;
      for (auto itt : comp) {
        tot[k] += coin[itt];
        grp[itt] = k;
      }
      comp.clear();
    }
  }
  for (int i = 1; i <= N; ++i)
  {
    for (auto it : adj[i]) {
      if (grp[it] != grp[i]) {
        scc[grp[i]].push_back(grp[it]);
      }
    }
  }

  fill(vis + 1, vis + n + 1 , false);
  for (int i = 1; i <= k; ++i)
  {
    if (!vis[i])dfs3(i);
  }
  int res = 0;
  for (int i = 1; i <= k; ++i)
  {
    res = max(res, dp[i]);
  }
  cout << res << endl;

}
