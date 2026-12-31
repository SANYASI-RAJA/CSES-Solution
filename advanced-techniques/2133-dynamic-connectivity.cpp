// Problem: Dynamic Connectivity
// Link: https://cses.fi/problemset/task/2133
// Topic: Advanced Techniques

#include <bits/stdc++.h>
using namespace std;

#define MAXN 300001
struct DSUrollback {
  int n;
  int par[MAXN], rank[MAXN];
  vector<pair<int, int>>stk;
  int cur = -1, comp, compsz[MAXN];;

  void init(int n) {
    cur = -1;
    comp = n;
    for (int i = 0; i < n; i++) {
      par[i] = i;
      rank[i] = 1;
    }
  }

  int find(int x) {
    if (x != par[x]) {
      return find(par[x]);
    }
    return x;
  }

  void merge(int x, int y) {
    int xroot = find(x), yroot = find(y);
    if (xroot != yroot) {
      if (rank[xroot] > rank[yroot]) {
        par[yroot] = xroot;
        rank[xroot] += rank[yroot];
        stk.push_back({yroot, xroot});
      }
      else {
        par[xroot] = yroot;
        rank[yroot] += rank[xroot];
        stk.push_back({xroot, yroot});
      }
      cur++;
      compsz[cur] = comp;
      comp--;
    }
  }

  void rollback(int st) {
    while (cur > st) {
      par[stk[cur].first] = stk[cur].first;
      rank[stk[cur].second] -= rank[stk[cur].first];
      comp = compsz[cur];
      cur--;
      stk.pop_back();
    }
  }
} dsu;

vector<pair<int, int>>res;
vector<pair<int, int>>t[1200001];
int query[300001];
pair<int, int> eed;
void update(int ind, int l, int r, int lq, int rq) {
  if (lq > r || l > rq)return;
  if (lq <= l && r <= rq) {
    t[ind].emplace_back(eed);
    return;
  }
  int mid = l + (r - l) / 2;
  update(ind << 1, l, mid, lq, rq);
  update(ind << 1 | 1, mid + 1, r, lq, rq);
}

void dfs(int ind, int l, int r) {
  int prev = dsu.cur;
  for (auto it : t[ind]) {
    dsu.merge(it.first, it.second);
  }
  if (l == r) {
    if (query[l] != -1) {
      res.emplace_back(query[l], dsu.comp);
    }
  }
  else {
    int mid = l + (r - l) / 2;
    dfs(ind << 1, l, mid);
    dfs(ind << 1 | 1, mid + 1, r);
  }
  dsu.rollback(prev);
}

int main() {
  int n, m, k; cin >> n >> m >> k;
  dsu.init(n);
  map<pair<int, int>, int>mp;

  for (int i = 0; i < 300001; ++i)
  {
    query[i] = -1;
  }
  vector<pair<int, int>>edges;
  for (int i = 0; i < m; ++i)
  {
    int a, b; cin >> a >> b;
    if (a > b)swap(a, b);
    mp[ {a, b}] = 0;

  }
  vector<vector<int>>queries(k, vector<int>(3));
  query[0] = 0;
  for (int i = 0; i < k; ++i)
  {
    int ch; cin >> ch;
    if (ch == 1) {
      int a, b; cin >> a >> b;
      if (a > b)swap(a, b);
      mp[ {a, b}] = i + 1;
      query[i + 1] = i + 1;
    }
    else if (ch == 2) {
      int a, b; cin >> a >> b;
      if (a > b)swap(a, b);
      eed = {a, b};
      update(1, 0, k, mp[eed], i);
      if (mp.find(eed) != mp.end())mp.erase(mp.find(eed));
      query[i + 1] = i + 1;
    }
    else {
      query[i] = i;
    }


  }
  for (auto it : mp) {
    eed = it.first;
    update(1, 0, k, it.second, k);
  }
  dfs(1, 0, k);
  sort(res.begin(), res.end());
  for (auto it : res) {
    cout << it.second << " ";
  }
}
