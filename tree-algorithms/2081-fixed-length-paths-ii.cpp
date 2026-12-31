// Problem: Fixed-Length Paths II
// Link: https://cses.fi/problemset/task/2081
// Topic: Tree Algorithms

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MAXN = 200005;

int n, k1, k2;
vector<int> graph[MAXN];
ll result = 0;

int getValue(deque<int> &dq, int idx) {
	if (idx < 0) return dq[0];
	if (idx >= (int)dq.size()) return 0;
	return dq[idx];
}

void mergeDeque(deque<int> &a, deque<int> &b) {
	if (a.size() < b.size()) swap(a, b);

	for (int i = 0; i < (int)b.size(); i++) {
		ll countB = getValue(b, i) - getValue(b, i + 1);
		ll countA = getValue(a, k1 - i) - getValue(a, k2 - i + 1);
		result += countB * countA;
	}

	for (int i = 0; i < (int)b.size(); i++) {
		a[i] += b[i];
	}
}

deque<int> dfs(int node, int parent) {
	deque<int> current{1};

	for (int neighbor : graph[node]) {
		if (neighbor == parent) continue;

		deque<int> child = dfs(neighbor, node);
		child.push_front(child.front());
		mergeDeque(current, child);
	}

	return current;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	cin >> n >> k1 >> k2;

	for (int i = 1; i < n; i++) {
		int u, v;
		cin >> u >> v;
		graph[u].push_back(v);
		graph[v].push_back(u);
	}

	dfs(1, -1);

	cout << result;

	return 0;
}
