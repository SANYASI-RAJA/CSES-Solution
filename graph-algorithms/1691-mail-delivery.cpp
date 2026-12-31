// Problem: Mail Delivery
// Link: https://cses.fi/problemset/task/1691
// Topic: Graph Algorithms

#include <bits/stdc++.h>
using namespace std;
#define int long long



signed main() {

  int n, m; cin >> n >> m;
  vector<pair<int, int>>adj[n + 1];
  for (int i = 0; i < m; ++i)
  {
    int a, b; cin >> a >> b;
    adj[a].push_back({b, i});
    adj[b].push_back({a, i});
  }
  bool chk = true;
  for ( int i = 1; i <= n; i++) {
    if ((int)(adj[i].size()) % 2 == 1) {
      chk = false;
      break;
    }
  }
  if (chk == false) {
    cout << "IMPOSSIBLE" << endl;
  }
  else {
    stack<int>st;
    vector<int>res;
    vector<int>vis(m + 1);
    st.push(1);
    while (!st.empty()) {
      auto it = st.top();
      bool chk = false;
      while (!adj[it].empty()) {
        auto [u, ind] = adj[it].back();
        adj[it].pop_back();
        if (!vis[ind]) {
          st.push(u);
          vis[ind] = true;
          chk = true;
          break;
        }

      }
      if (!chk) {
        res.push_back(it);
        st.pop();
      }
    }
    if ((int)res.size() != m + 1)cout << "IMPOSSIBLE" << endl;
    else {
      for (auto it : res) {
        cout << it << " ";
      }
      cout << endl;
    }
  }
}
