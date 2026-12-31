// Problem: Tree Isomorphism I
// Link: https://cses.fi/problemset/task/1700
// Topic: Advanced Graph Problems

#include<bits/stdc++.h>
using namespace std;

const int MAXN = 2e5 + 5;
vector<int>adj[2][MAXN];
int cnt = 0, val[2][MAXN];
map<vector<int>, int>mp;

void dfs(int id, int u, int par) {
	vector<int>ch;
	for (auto it : adj[id][u]) {
		if (it == par)continue;
		dfs(id, it, u);
		ch.push_back(val[id][it]);
	}
	sort(ch.begin(), ch.end());
	if (!mp[ch])mp[ch] = ++cnt;
	val[id][u] = mp[ch];
}



int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);
	int t; cin >> t;
	while (t--) {
		int n; cin >> n;
		for (int i = 0; i < 2; ++i)
		{
			for (int j = 0; j < n - 1; ++j)
			{
				int a, b; cin >> a >> b;
				adj[i][a].push_back(b);
				adj[i][b].push_back(a);
			}
			dfs(i, 1, -1);
		}
		if (val[0][1] == val[1][1]) {
			cout << "YES" << endl;
		}

		else cout << "NO" << endl;
		for (int i = 0; i < 2; ++i)
		{
			for (int j = 0; j <= n; ++j)
			{
				adj[i][j].clear();
			}
		}
	}

}
