// Problem: Tree Isomorphism II
// Link: https://cses.fi/problemset/task/1701
// Topic: Advanced Graph Problems

#include<bits/stdc++.h>
using namespace std;

const int MAXN = 2e5 + 5;

vector<int> adj[2][MAXN];
int val[2][MAXN];

map<vector<int>, int> mp;
int cnt;

void dfs(int id, int u, int par) {
	vector<int> ch;
	for (auto v : adj[id][u]) {
		if (v == par) continue;
		dfs(id, v, u);
		ch.push_back(val[id][v]);
	}
	sort(ch.begin(), ch.end());
	if (!mp[ch]) mp[ch] = ++cnt;
	val[id][u] = mp[ch];
}

pair<int, int> farthest(int id, int src, int n) {
	vector<int> dist(n + 1, -1);
	queue<int> q;
	q.push(src);
	dist[src] = 0;

	int last = src;

	while (!q.empty()) {
		int u = q.front(); q.pop();
		last = u;
		for (auto v : adj[id][u]) {
			if (dist[v] == -1) {
				dist[v] = dist[u] + 1;
				q.push(v);
			}
		}
	}
	return {last, dist[last]};
}

vector<int> get_centers(int id, int n) {
	auto [u, _] = farthest(id, 1, n);

	vector<int> dist(n + 1, -1), parent(n + 1, -1);
	queue<int> q;
	q.push(u);
	dist[u] = 0;

	int v = u;

	while (!q.empty()) {
		int x = q.front(); q.pop();
		v = x;
		for (auto to : adj[id][x]) {
			if (dist[to] == -1) {
				dist[to] = dist[x] + 1;
				parent[to] = x;
				q.push(to);
			}
		}
	}

	vector<int> path;
	while (v != -1) {
		path.push_back(v);
		v = parent[v];
	}

	int m = path.size();

	if (m % 2 == 1) {
		return {path[m / 2]};
	} else {
		return {path[m / 2], path[m / 2 - 1]};
	}
}

bool check(int r1, int r2) {
	mp.clear();
	cnt = 0;

	dfs(0, r1, -1);
	dfs(1, r2, -1);

	return val[0][r1] == val[1][r2];
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);

	int t; cin >> t;
	while (t--) {
		int n; cin >> n;

		for (int i = 0; i < 2; i++) {
			for (int j = 1; j <= n; j++) {
				adj[i][j].clear();
			}
		}

		for (int i = 0; i < n - 1; i++) {
			int a, b; cin >> a >> b;
			adj[0][a].push_back(b);
			adj[0][b].push_back(a);
		}

		for (int i = 0; i < n - 1; i++) {
			int a, b; cin >> a >> b;
			adj[1][a].push_back(b);
			adj[1][b].push_back(a);
		}

		vector<int> c1 = get_centers(0, n);
		vector<int> c2 = get_centers(1, n);

		bool ok = false;

		for (int x : c1) {
			for (int y : c2) {
				if (check(x, y)) {
					ok = true;
					break;
				}
			}
			if (ok) break;
		}

		cout << (ok ? "YES\n" : "NO\n");
	}
}
