// Problem: Distinct Routes
// Link: https://cses.fi/problemset/task/1711
// Topic: Graph Algorithms

#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<vector<int>> capacity, adj;
vector<vector<int>> original;

int bfs(int s, int t, vector<int>& parent) {
	fill(parent.begin(), parent.end(), -1);
	parent[s] = -2;
	queue<pair<int, int>> q;
	q.push({s, INT_MAX});
	while (!q.empty()) {
		int cur = q.front().first;
		int flow = q.front().second;
		q.pop();
		for (int next : adj[cur]) {
			if (parent[next] == -1 && capacity[cur][next] > 0) {
				parent[next] = cur;
				int new_flow = min(flow, capacity[cur][next]);
				if (next == t) return new_flow;
				q.push({next, new_flow});
			}
		}
	}
	return 0;
}

int maxflow(int s, int t) {
	int flow = 0;
	vector<int> parent(n + 1);
	int new_flow;
	while (new_flow = bfs(s, t, parent)) {
		flow += new_flow;
		int cur = t;
		while (cur != s) {
			int prev = parent[cur];
			capacity[prev][cur] -= new_flow;
			capacity[cur][prev] += new_flow;
			cur = prev;
		}
	}
	return flow;
}

vector<vector<int>> paths;

void dfs(int u, int t, vector<int>& path) {
	if (u == t) {
		paths.push_back(path);
		return;
	}
	for (int v : adj[u]) {
		if (original[u][v] == 1 && capacity[u][v] == 0) {
			original[u][v] = 0;
			path.push_back(v);
			dfs(v, t, path);
			return;
		}
	}
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(NULL);

	cin >> n >> m;

	capacity.assign(n + 1, vector<int>(n + 1, 0));
	original.assign(n + 1, vector<int>(n + 1, 0));
	adj.assign(n + 1, vector<int>());

	for (int i = 0; i < m; i++) {
		int a, b;
		cin >> a >> b;
		adj[a].push_back(b);
		adj[b].push_back(a);
		capacity[a][b] = 1;
		original[a][b] = 1;
	}

	int flow = maxflow(1, n);

	cout << flow << '\n';

	for (int i = 0; i < flow; i++) {
		vector<int> path;
		path.push_back(1);
		dfs(1, n, path);
	}

	for (auto &p : paths) {
		cout << p.size() << '\n';
		for (int x : p) cout << x << " ";
		cout << '\n';
	}

	return 0;
}
