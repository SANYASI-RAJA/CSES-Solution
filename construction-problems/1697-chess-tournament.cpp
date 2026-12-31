// Problem: Chess Tournament
// Link: https://cses.fi/problemset/task/1697
// Topic: Construction Problems

#include <bits/stdc++.h>

using namespace std;

int main() {
  int n; cin >> n;
  vector<int>v(n);
  int sm = 0;
  set<pair<int, int>>st;
  for (int i = 0; i < n; ++i)
  {
    cin >> v[i];
    sm += v[i];
    st.insert({v[i], i});
  }
  vector<pair<int, int>>res;
  while (st.size() >= 2) {
    auto [val1, ind1] = *st.begin();
    st.erase({val1, ind1});
    vector<pair<int, int>>temp;
    while (val1 && st.size() > 0) {
      auto [val2, ind2] = *st.rbegin();
      st.erase({val2, ind2});
      res.push_back({ind1 + 1, ind2 + 1});
      val1--;
      val2--;
      temp.push_back({val2, ind2});
    }
    for (auto& it : temp) {
      if (it.first > 0)
        st.insert(it);
    }
  }
  int sz = res.size();
  if (2 * sz != sm) {
    cout << "IMPOSSIBLE" << endl;
  }
  else {
    cout << res.size() << endl;
    for (auto it : res) {
      cout << it.first << " " << it.second << endl;
    }
  }
}
