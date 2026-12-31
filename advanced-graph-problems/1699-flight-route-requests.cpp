// Problem: Flight Route Requests
// Link: https://cses.fi/problemset/task/1699
// Topic: Advanced Graph Problems

#include<bits/stdc++.h>
using namespace std;

const int N = 2e5 + 5;
vector<int>adj[N], grp[N];
int vis[N];


class DisjointSet {
	vector<int>rank, parent, size;
public:
	DisjointSet(int n) {
		rank.resize(n + 1, 0);
		parent.resize(n + 1);
		size.resize(n + 1, 1);
		for (int i = 0; i <= n; i++) {
			parent[i] = i;
		}
	}

	int findUPar(int node) {
		if (node == parent[node])
			return node;
		return parent[node] = findUPar(parent[node]);
	}

	void unionByRank(int u, int v) {
		int ulp_u = findUPar(u);
		int ulp_v = findUPar(v);
		if (ulp_u == ulp_v)return;
		if (rank[ulp_u] < rank[ulp_v]) {
			parent[ulp_u] = ulp_v;
		}
		else if (rank[ulp_v] < rank[ulp_u]) {
			parent[ulp_v] = ulp_u;
		}
		else {
			parent[ulp_v] = ulp_u;
			rank[ulp_u]++;
		}


	}


	void unionBySize(int u, int v) {
		int ulp_u = findUPar(u);
		int ulp_v = findUPar(v);
		if (ulp_u == ulp_v)return;
		if (size[ulp_u] < size[ulp_v]) {
			parent[ulp_u] = ulp_v;
			size[ulp_v] += size[ulp_u];
		}
		else {
			parent[ulp_v] = ulp_u;
			size[ulp_u] += size[ulp_v];
		}

	}

};

bool dfs(int u) {
	vis[u] = -1;

	bool hasCycle = false;
	for (auto it : adj[u]) {
		if (vis[it] == -1)return true;
		else if (vis[it] == 0) hasCycle |= dfs(it);
	}
	vis[u] = 1;
	return hasCycle;
}



int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);

	int n, m; cin >> n >> m;
	DisjointSet ds(n + 1);
	for (int i = 0; i < m; ++i)
	{
		int a, b; cin >> a >> b;
		adj[a].push_back(b);
		ds.unionBySize(a, b);
	}
	int cnt = 0;
	map<int, int>mp;
	for (int i = 1; i <= n; ++i)
	{
		int par = ds.findUPar(i);
		if (!mp[par])mp[par] = ++cnt;
		grp[mp[par]].push_back(i);
	}
	int res = 0;
	for (int i = 1; i <= cnt; ++i)
	{
		int sz = grp[i].size();
		bool hasCycle = false;
		for (auto it : grp[i]) {
			if (!hasCycle && vis[it] == 0) {
				hasCycle |= dfs(it);
			}
		}
		if (hasCycle)res += sz;
		else res += (sz - 1);
	}
	cout << res << endl;


}
