// Problem: Tree Coin Collecting II
// Link: https://cses.fi/problemset/task/3149
// Topic: Advanced Graph Problems

#pragma GCC optimize("O3,unroll-loops")
#include<bits/stdc++.h>
using namespace std;

const int MAXN = 2e5 + 5;
const int MAXT = 4e5 + 5;
const int INF = 1e9;

vector<int> tree[MAXN], adj[MAXT];

int n, q, c[MAXN];
int down[MAXN], total_coins = 0, total_edges = 0;

int node_in[MAXN], is_edge[MAXT], edge_in[MAXT];
int prt1[MAXN];
int dista[MAXN];

void dfs_down(int u, int p) {
	down[u] = c[u];
	prt1[u] = p;
	for (int v : tree[u]) {
		if (v == p) continue;
		dfs_down(v, u);
		down[u] += down[v];
	}
}

void dfs_edges(int u, int p) {
	for (int v : tree[u]) {
		if (v == p) continue;
		if (down[v] > 0 && total_coins - down[v] > 0) total_edges++;
		dfs_edges(v, u);
	}
}

int que[MAXN];

void bfs() {
	int l = 0, r = 0;
	for (int i = 1; i <= n; i++) {
		if (node_in[i]) {
			dista[i] = 0;
			que[r++] = i;
		} else dista[i] = INF;
	}

	while (l < r) {
		int u = que[l++];
		for (int v : tree[u]) {
			if (dista[v] > dista[u] + 1) {
				dista[v] = dista[u] + 1;
				que[r++] = v;
			}
		}
	}
}

int p2[MAXN], sz2[MAXN], dep2[MAXN], tp2[MAXN], id2[MAXN], cnt2 = 0;
int st_min[2 * MAXN];

int dfs2(int u, int p) {
	p2[u] = p; sz2[u] = 1;
	for (int v : tree[u]) {
		if (v == p) continue;
		dep2[v] = dep2[u] + 1;
		sz2[u] += dfs2(v, u);
	}
	return sz2[u];
}

void hld2(int u, int p, int top) {
	id2[u] = cnt2++;
	tp2[u] = top;

	int heavy = -1, mx = -1;
	for (int v : tree[u]) {
		if (v == p) continue;
		if (sz2[v] > mx) mx = sz2[v], heavy = v;
	}

	if (heavy != -1) hld2(heavy, u, top);
	for (int v : tree[u]) {
		if (v == p || v == heavy) continue;
		hld2(v, u, v);
	}
}

int qry2(int l, int r) {
	int res = INF;
	for (l += cnt2, r += cnt2 + 1; l < r; l >>= 1, r >>= 1) {
		if (l & 1) res = min(res, st_min[l++]);
		if (r & 1) res = min(res, st_min[--r]);
	}
	return res;
}

int path_min(int u, int v) {
	int res = INF;
	while (tp2[u] != tp2[v]) {
		if (dep2[tp2[u]] < dep2[tp2[v]]) swap(u, v);
		res = min(res, qry2(id2[tp2[u]], id2[u]));
		u = p2[tp2[u]];
	}
	if (dep2[u] > dep2[v]) swap(u, v);
	res = min(res, qry2(id2[u], id2[v]));
	return res;
}

int p[MAXT], sz[MAXT], dep[MAXT], tp[MAXT], id[MAXT], cnt = 0;
int st_sum[2 * MAXT];

int dfs(int u, int p0) {
	p[u] = p0; sz[u] = 1;
	for (int v : adj[u]) {
		if (v == p0) continue;
		dep[v] = dep[u] + 1;
		sz[u] += dfs(v, u);
	}
	return sz[u];
}

void hld(int u, int p0, int top) {
	id[u] = cnt++;
	tp[u] = top;

	int heavy = -1, mx = -1;
	for (int v : adj[u]) {
		if (v == p0) continue;
		if (sz[v] > mx) mx = sz[v], heavy = v;
	}

	if (heavy != -1) hld(heavy, u, top);
	for (int v : adj[u]) {
		if (v == p0 || v == heavy) continue;
		hld(v, u, v);
	}
}

int qry(int l, int r) {
	int res = 0;
	for (l += cnt, r += cnt + 1; l < r; l >>= 1, r >>= 1) {
		if (l & 1) res += st_sum[l++];
		if (r & 1) res += st_sum[--r];
	}
	return res;
}

int path_sum(int u, int v) {
	int res = 0;
	while (tp[u] != tp[v]) {
		if (dep[tp[u]] < dep[tp[v]]) swap(u, v);
		res += qry(id[tp[u]], id[u]);
		u = p[tp[u]];
	}
	if (dep[u] > dep[v]) swap(u, v);
	res += qry(id[u], id[v]);
	return res;
}

int lca(int u, int v) {
	while (tp2[u] != tp2[v]) {
		if (dep2[tp2[u]] < dep2[tp2[v]]) v = p2[tp2[v]];
		else u = p2[tp2[u]];
	}
	return dep2[u] < dep2[v] ? u : v;
}

int dist(int u, int v) {
	int L = lca(u, v);
	return dep2[u] + dep2[v] - 2 * dep2[L];
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);

	cin >> n >> q;

	for (int i = 1; i <= n; i++) {
		cin >> c[i];
		total_coins += c[i];
		tree[i].reserve(2);
	}

	vector<pair<int, int>> edges;

	for (int i = 1; i < n; i++) {
		int u, v; cin >> u >> v;
		edges.push_back({u, v});
		tree[u].push_back(v);
		tree[v].push_back(u);
	}

	dfs_down(1, 0);
	dfs_edges(1, 0);

	for (int u = 1; u <= n; u++) {
		int cnt = 0;

		for (int v : tree[u]) {
			if (v == prt1[u]) continue;
			if (down[v] > 0) cnt++;
		}

		int parent_side = total_coins - down[u];
		if (parent_side > 0) cnt++;

		if (c[u]) node_in[u] = 1;
		else node_in[u] = (cnt >= 2);
	}

	bfs();
	int tot = n;
	for (auto &e : edges) {
		int u = e.first, v = e.second;
		++tot;
		is_edge[tot] = 1;
		adj[u].push_back(tot);
		adj[tot].push_back(u);
		adj[v].push_back(tot);
		adj[tot].push_back(v);
	}

	dfs(1, 0); hld(1, 0, 1);
	dfs2(1, 0); hld2(1, 0, 1);

	for (int i = 0; i < edges.size(); i++) {
		int u = edges[i].first;
		int v = edges[i].second;
		int node = n + i + 1;
		int child = (p2[u] == v ? u : v);
		edge_in[node] = (down[child] > 0 && total_coins - down[child] > 0);
	}

	for (int i = 0; i < cnt; i++) st_sum[i + cnt] = 0;
	for (int i = 1; i <= tot; i++)
		if (is_edge[i]) st_sum[id[i] + cnt] = edge_in[i];
	for (int i = cnt - 1; i > 0; i--)
		st_sum[i] = st_sum[2 * i] + st_sum[2 * i + 1];

	for (int i = 0; i < cnt2; i++) st_min[i + cnt2] = INF;
	for (int i = 1; i <= n; i++)
		st_min[id2[i] + cnt2] = dista[i];
	for (int i = cnt2 - 1; i > 0; i--)
		st_min[i] = min(st_min[2 * i], st_min[2 * i + 1]);

	while (q--) {
		int u, v; cin >> u >> v;

		int overlap = path_sum(u, v);
		int best = path_min(u, v);
		int d = dist(u, v);
		int ans = d + 2 * total_edges - 2 * overlap + 2 * best;
		cout << ans << '\n';
	}
}
