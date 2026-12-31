// Problem: Teleporters Path
// Link: https://cses.fi/problemset/task/1693
// Topic: Graph Algorithms

#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 10;
vector<int>adj[N];
vector<int>res;
void dfs(int u) {
  while (adj[u].size()) {
    int a = adj[u].back();
    adj[u].pop_back();
    dfs(a);
  }
  res.push_back(u);
}

signed main() {

  int n, m; cin >> n >> m;
  vector<int>in(n + 1), out(n + 1);
  for (int i = 0; i < m; ++i)
  {
    int a, b; cin >> a >> b;
    adj[a].push_back(b);
    in[b]++;
    out[a]++;
  }
  int cnt = 0, a = 0, b = 0;
  int fs = 0, sc = 0;
  for (int i = 1; i <= n; ++i)
  {
    int val = in[i] - out[i];
    if (val == 0)cnt++;
    else if (val == 1) {
      b++;
      sc = i;
    }
    else if (val == -1) {
      a++;
      fs = i;
    }
  }

  if (b != 1 || a != 1 || cnt != n - 2 || fs != 1 || sc != n) {
    cout << "IMPOSSIBLE" << endl;
  }
  else {
    dfs(1);
    if (res.size() != m + 1) {
      cout << "IMPOSSIBLE" << endl;
    }
    else {
      reverse(res.begin(), res.end());
      for (auto it : res) {
        cout << it << " ";
      }
      cout << endl;
    }
  }
}
