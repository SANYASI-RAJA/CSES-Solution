// Problem: New Flight Routes
// Link: https://cses.fi/problemset/task/1685
// Topic: Advanced Graph Problems

#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<vector<int>> g;

vector<int> val, comp, st;
int timer = 0, scc_count = 0;

int dfs(int u) {
	val[u] = ++timer;
	int low = val[u];
	st.push_back(u);

	for (int v : g[u]) {
		if (comp[v] == -1) {
			if (val[v] == 0) low = min(low, dfs(v));
			else low = min(low, val[v]);
		}
	}

	if (low == val[u]) {
		while (true) {
			int x = st.back();
			st.pop_back();
			comp[x] = scc_count;
			if (x == u) break;
		}
		scc_count++;
	}

	return low;
}

int main() {
	cin >> n >> m;
	g.resize(n);

	for (int i = 0; i < m; i++) {
		int a, b;
		cin >> a >> b;
		a--, b--;
		g[a].push_back(b);
	}

	val.assign(n, 0);
	comp.assign(n, -1);

	for (int i = 0; i < n; i++) {
		if (comp[i] == -1) dfs(i);
	}

	if (scc_count == 1) {
		cout << 0 << "\n";
		return 0;
	}

	vector<int> repr(scc_count);
	for (int i = 0; i < n; i++) {
		repr[comp[i]] = i;
	}

	vector<vector<int>> dag(scc_count), dag_rev(scc_count);
	vector<int> is_source(scc_count, 1), is_sink(scc_count, 1);

	for (int u = 0; u < n; u++) {
		for (int v : g[u]) {
			if (comp[u] != comp[v]) {
				dag[comp[u]].push_back(comp[v]);
				dag_rev[comp[v]].push_back(comp[u]);
				is_sink[comp[u]] = 0;
				is_source[comp[v]] = 0;
			}
		}
	}

	vector<int> reach_sink(scc_count, -1), reach_source(scc_count, -1);

	for (int i = 0; i < scc_count; i++) {
		if (is_sink[i]) reach_sink[i] = i;
		for (int v : dag_rev[i]) {
			reach_sink[v] = reach_sink[i];
		}
	}

	for (int i = scc_count - 1; i >= 0; i--) {
		if (is_source[i]) reach_source[i] = i;
		for (int v : dag[i]) {
			reach_source[v] = reach_source[i];
		}
	}

	vector<int> L(scc_count, -1), R(scc_count, -1);
	vector<int> degL(scc_count, 0), degR(scc_count, 0);

	int cntL = 0, cntR = 0;

	for (int i = 0; i < scc_count; i++) {
		if (is_source[i]) {
			L[i] = reach_sink[i];
			degR[L[i]]++;
			cntL++;
		}
		if (is_sink[i]) {
			R[i] = reach_source[i];
			degL[R[i]]++;
			cntR++;
		}
	}

	vector<int> freeL, freeR;

	for (int i = 0; i < scc_count; i++) {
		if (L[i] != -1 && degL[i] == 0) freeL.push_back(i);
		if (R[i] != -1 && degR[i] == 0) freeR.push_back(i);
	}

	auto remove = [&](int i, vector<int> &A, vector<int> &freeB, vector<int> &degB, int &cntA) {
		cntA--;
		if (--degB[A[i]] == 0) freeB.push_back(A[i]);
		A[i] = -1;
	};

	vector<pair<int, int>> ans;

	while (true) {
		if (!freeL.empty() && !freeR.empty()) {
			int l = freeL.back(); freeL.pop_back();
			int r = freeR.back(); freeR.pop_back();
			ans.push_back({r, l});
			remove(l, L, freeR, degR, cntL);
			remove(r, R, freeL, degL, cntR);
		}
		else if (!freeL.empty() && cntL > cntR) {
			int l = freeL.back(); freeL.pop_back();
			ans.push_back({L[l], l});
			remove(l, L, freeR, degR, cntL);
		}
		else if (!freeR.empty() && cntR > cntL) {
			int r = freeR.back(); freeR.pop_back();
			ans.push_back({r, R[r]});
			remove(r, R, freeL, degL, cntR);
		}
		else if (freeR.empty()) {
			vector<int> A, B;
			for (int i = 0; i < scc_count; i++) {
				if (L[i] != -1) {
					A.push_back(i);
					B.push_back(L[i]);
				}
			}
			for (int i = 0; i < (int)A.size(); i++) {
				ans.push_back({B[i], A[(i + 1) % A.size()]});
			}
			break;
		}
		else if (freeL.empty()) {
			vector<int> A, B;
			for (int i = 0; i < scc_count; i++) {
				if (R[i] != -1) {
					B.push_back(i);
					A.push_back(R[i]);
				}
			}
			for (int i = 0; i < (int)A.size(); i++) {
				ans.push_back({B[i], A[(i + 1) % A.size()]});
			}
			break;
		}
	}

	cout << ans.size() << "\n";
	for (auto p : ans) {
		cout << repr[p.first] + 1 << " " << repr[p.second] + 1 << "\n";
	}

	return 0;
}
