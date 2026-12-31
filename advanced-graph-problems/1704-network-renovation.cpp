// Problem: Network Renovation
// Link: https://cses.fi/problemset/task/1704
// Topic: Advanced Graph Problems

#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5;
vector<int>adj[N];
vector<int>leaf;

void dfs(int u, int p) {
	if (adj[u].size() == 1)leaf.push_back(u);
	for (auto it : adj[u]) {
		if (it == p)continue;
		dfs(it, u);
	}
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(NULL);

	int n; cin >> n;
	for (int i = 0; i < n - 1; ++i)
	{
		int a, b; cin >> a >> b;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}
	dfs(1, 0);
	cout << (leaf.size() + 1) / 2 << endl;

	int sz = leaf.size();
	for (int i = 0; i < sz / 2; ++i)
	{
		cout << leaf[i] << " " << leaf[i + sz / 2] << endl;
	}
	if (sz % 2 == 1)cout << leaf[0] << " " << leaf.back();

}
