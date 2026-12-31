// Problem: Bus Companies
// Link: https://cses.fi/problemset/task/3158
// Topic: Advanced Graph Problems

#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(NULL);

	int n, m;
	cin >> n >> m;

	vector<int> c(m + 1);
	for (int i = 1; i <= m; i++) cin >> c[i];

	vector<vector<int>> adj(n + m + 1);

	for (int i = 1; i <= m; i++) {
		int k;
		cin >> k;
		vector<int> a(k);
		for (int j = 0; j < k; j++) cin >> a[j];

		int node = n + i;
		for (int u : a) {
			adj[u].push_back(node);
			adj[node].push_back(u);
		}
	}

	vector<int> dist(n + m + 1, LLONG_MAX);
	priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

	dist[1] = 0;
	pq.push({0, 1});

	while (!pq.empty()) {
		auto [d, u] = pq.top();
		pq.pop();

		if (d > dist[u]) continue;

		if (u > n) {
			int idx = u - n;
			for (auto v : adj[u]) {
				if (dist[v] > d) {
					dist[v] = d;
					pq.push({dist[v], v});
				}
			}
		} else {
			for (auto v : adj[u]) {
				int w = (v > n ? c[v - n] : 0);
				if (dist[v] > d + w) {
					dist[v] = d + w;
					pq.push({dist[v], v});
				}
			}
		}
	}

	for (int i = 1; i <= n; i++) cout << dist[i] << " ";
}
