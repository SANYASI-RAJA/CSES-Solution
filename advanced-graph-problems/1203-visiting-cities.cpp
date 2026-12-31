// Problem: Visiting Cities
// Link: https://cses.fi/problemset/task/1203
// Topic: Advanced Graph Problems

#include<bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long
const ll INF = 1e15;
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
uniform_int_distribution<ll> distrib((ll) 1e9, (ll) 2e9);
const ll MOD1 = distrib(rng);
const ll MOD2 = distrib(rng);
const int N = 2e5 + 5;
vector<pair<int, int>>adj[2][N];
vector<int>res;
int dist[2][N], ways[2][2][N];


void dijkstra(int id, int u) {
	priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>>pq;
	dist[id][u] = 0;
	ways[id][0][u] = 1;
	ways[id][1][u] = 1;
	pq.push({0, u});
	while (!pq.empty()) {
		int d = pq.top().first;
		int a = pq.top().second;
		pq.pop();
		if (dist[id][a] < d)continue;
		for (auto it : adj[id][a]) {
			int v = it.first, w = it.second;
			if (dist[id][v] > d + w) {
				ways[id][0][v] = ways[id][0][a];
				ways[id][1][v] = ways[id][1][a];
				dist[id][v] = d + w;
				pq.push({d + w, v});
			}
			else if (dist[id][v] == d + w) {
				ways[id][0][v] += ways[id][0][a];
				ways[id][0][v] %= MOD1;
				ways[id][1][v] += ways[id][1][a];
				ways[id][1][v] %= MOD2;
			}
		}
	}
}



signed main() {
	ios::sync_with_stdio(false);
	cin.tie(0);
	int n, m; cin >> n >> m;
	for (int t = 0; t < 2; t++)
		for (int i = 1; i <= n; i++)
			dist[t][i] = INF;
	for (int i = 0; i < m; ++i)
	{
		int a, b, w; cin >> a >> b >> w;
		adj[0][a].push_back({b, w});
		adj[1][b].push_back({a, w});
	}
	dijkstra(0, 1);
	dijkstra(1, n);
	int tot1 = ways[0][0][n], tot2 = ways[0][1][n];
	for (int i = 1; i <= n; ++i)
	{
		int fs = (ways[0][0][i] * ways[1][0][i]) % MOD1;
		int sc = (ways[0][1][i] * ways[1][1][i]) % MOD2;
		int tot = (dist[0][i] + dist[1][i]);
		if (fs == tot1 && sc == tot2 && tot == dist[0][n]) {
			res.push_back(i);
		}
	}
	cout << res.size() << endl;
	for (int i = 0; i < res.size(); ++i)
	{
		cout << res[i] << " ";
	}

}
