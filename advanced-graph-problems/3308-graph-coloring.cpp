// Problem: Graph Coloring
// Link: https://cses.fi/problemset/task/3308
// Topic: Advanced Graph Problems

#include <bits/stdc++.h>
using namespace std;

int n, m;
int adj[20];
bool independent[1 << 16];
int dp[1 << 16];
int parent[1 << 16];

int main() {
	ios::sync_with_stdio(false);
	cin.tie(NULL);

	cin >> n >> m;
	for (int i = 0; i < n; i++) adj[i] = 0;

	for (int i = 0; i < m; i++) {
		int a, b;
		cin >> a >> b;
		--a, --b;
		adj[a] |= (1 << b);
		adj[b] |= (1 << a);
	}

	int N = 1 << n;

	for (int mask = 0; mask < N; mask++) {
		bool ok = true;
		for (int i = 0; i < n; i++) {
			if (mask & (1 << i)) {
				if (adj[i] & mask) {
					ok = false;
					break;
				}
			}
		}
		independent[mask] = ok;
	}

	for (int i = 0; i < N; i++) dp[i] = 20;
	dp[0] = 0;

	for (int mask = 1; mask < N; mask++) {
		for (int sub = mask; sub; sub = (sub - 1) & mask) {
			if (independent[sub]) {
				if (dp[mask ^ sub] + 1 < dp[mask]) {
					dp[mask] = dp[mask ^ sub] + 1;
					parent[mask] = sub;
				}
			}
		}
	}

	int full = N - 1;
	cout << dp[full] << "\n";

	vector<int> color(n);
	int cur = full, c = 1;

	while (cur) {
		int sub = parent[cur];
		for (int i = 0; i < n; i++) {
			if (sub & (1 << i)) {
				color[i] = c;
			}
		}
		cur ^= sub;
		c++;
	}

	for (int i = 0; i < n; i++) {
		cout << color[i] << " ";
	}
	cout << "\n";
}
