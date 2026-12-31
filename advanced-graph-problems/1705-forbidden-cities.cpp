// Problem: Forbidden Cities
// Link: https://cses.fi/problemset/task/1705
// Topic: Advanced Graph Problems

#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int mxN = 2e5;

int n, m, q;
int tin[mxN], low[mxN], timer;
int st[mxN], top;
int comp_id;
int depth[2 * mxN];
int up[2 * mxN][19];
int val[2 * mxN];

vector<int> g[mxN];
vector<int> tree[2 * mxN];

void build_block_cut(int u, int p) {
	tin[u] = low[u] = ++timer;
	st[top++] = u;

	for (int v : g[u]) {
		if (v == p) continue;
		if (!tin[v]) {
			build_block_cut(v, u);
			if (low[v] >= tin[u]) {
				int id = n + comp_id++;
				tree[u].push_back(id);
				tree[id].push_back(u);

				while (true) {
					int x = st[--top];
					tree[id].push_back(x);
					tree[x].push_back(id);
					if (x == v) break;
				}
			}
			low[u] = min(low[u], low[v]);
		} else {
			low[u] = min(low[u], tin[v]);
		}
	}
}

void build_lca(int u, int p) {
	up[u][0] = p;
	for (int i = 1; i < 19; i++)
		up[u][i] = up[up[u][i - 1]][i - 1];

	val[u] += (u < n);

	for (int v : tree[u]) {
		if (v == p) continue;
		val[v] = val[u];
		depth[v] = depth[u] + 1;
		build_lca(v, u);
	}
}

int lca(int u, int v) {
	if (depth[u] < depth[v]) swap(u, v);

	for (int i = 18; i >= 0; i--) {
		if (depth[u] - (1 << i) >= depth[v])
			u = up[u][i];
	}

	if (u == v) return u;

	for (int i = 18; i >= 0; i--) {
		if (up[u][i] != up[v][i]) {
			u = up[u][i];
			v = up[v][i];
		}
	}

	return up[u][0];
}

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);

	cin >> n >> m >> q;

	for (int i = 0; i < m; i++) {
		int u, v;
		cin >> u >> v;
		--u, --v;
		g[u].push_back(v);
		g[v].push_back(u);
	}

	build_block_cut(0, -1);
	build_lca(0, 0);

	while (q--) {
		int a, b, c;
		cin >> a >> b >> c;
		--a, --b, --c;

		int L = lca(a, b);

		if (lca(a, c) == c && lca(c, L) == L)
			cout << "NO" << endl;
		else if (lca(b, c) == c && lca(c, L) == L)
			cout << "NO" << endl;
		else
			cout << "YES" << endl;
	}
}
