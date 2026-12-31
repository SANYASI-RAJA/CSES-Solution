// Problem: Critical Cities
// Link: https://cses.fi/problemset/task/1703
// Topic: Advanced Graph Problems

#include<bits/stdc++.h>
using namespace std;

const int N = 2e5 + 5;
vector<int>adj[N];
vector<int>vis;
vector<int>val;
int r;

int dfs1(int u, int n) {
	vis[u] = 1;
	val.push_back(u);
	if (u == n)return 1;
	for (auto it : adj[u]) {
		if (!vis[it] && dfs1(it, n))return 1;
	}
	val.pop_back();
	return 0;
}

void dfs2(int u) {
	vis[u] = r;
	for (auto it : adj[u]) {
		r = max(r, vis[it]);
		if (vis[it] == -1)dfs2(it);
	}
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);
	int n, m; cin >> n >> m;
	vis.resize(n + 1);
	for (int i = 0; i < m; ++i)
	{
		int a, b; cin >> a >> b;
		adj[a].push_back(b);
	}
	dfs1(1, n);
	vis.assign(n + 1, -1);
	vector<int>res;
	int len = val.size();
	for (int i = 0; i < len; ++i)
	{
		vis[val[i]] = i;
	}
	for (int i = 0; i < len; ++i)
	{
		if (r <= i)res.push_back(val[i]);
		dfs2(val[i]);
	}
	sort(res.begin(), res.end());
	int sz = res.size();
	cout << sz << endl;
	for (auto it : res) {
		cout << it << " ";
	}

}
