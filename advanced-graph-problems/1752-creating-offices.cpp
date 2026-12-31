// Problem: Creating Offices
// Link: https://cses.fi/problemset/task/1752
// Topic: Advanced Graph Problems

#include <bits/stdc++.h>
using namespace std;

#define int long long

const int inf = 1e9;

int n, d;
vector<vector<int>> g;
vector<int> lvl, h, s, ans;

void dfs(int node, int parent, int depth) {
	lvl[node] = depth;
	h[node] = inf;
	s[node] = node;

	for (int child : g[node]) {
		if (child == parent) continue;

		dfs(child, node, depth + 1);

		if (s[child]) {
			int dist = 2 * (lvl[s[child]] - lvl[node]);

			if (dist >= d) {
				ans.push_back(s[child]);
				h[child] = lvl[s[child]];
			} else {
				if (lvl[s[child]] > lvl[s[node]])
					s[node] = s[child];
			}
		}

		h[node] = min(h[node], h[child]);
	}

	if (s[node]) {
		int dist = lvl[s[node]] + h[node] - 2 * lvl[node];
		if (dist < d) s[node] = 0;
	}
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	cin >> n >> d;

	g.resize(n + 1);
	lvl.resize(n + 1);
	h.resize(n + 1);
	s.resize(n + 1);

	for (int i = 0; i < n - 1; i++) {
		int a, b;
		cin >> a >> b;
		g[a].push_back(b);
		g[b].push_back(a);
	}

	dfs(1, 0, 0);

	if (s[1]) ans.push_back(s[1]);

	cout << ans.size() << endl;
	for (int i = 0; i < (int)ans.size(); i++) {
		cout << ans[i] << ' ';
	}

	return 0;
}
