// Problem: Increasing Subsequence II
// Link: https://cses.fi/problemset/task/1748
// Topic: Dynamic Programming

#include <bits/stdc++.h>
#define int long long
using namespace std;

const int MOD = 1e9 + 7;

class sgtree {
public:
	vector<int> seg;

	sgtree(int n) {
		seg.resize(4 * n, 0);
	}

	void update(int ind, int l, int r, int i, int val) {
		if (l == r) {
			seg[ind] = (seg[ind] + val) % MOD;
			return;
		}
		int mid = (l + r) / 2;
		if (i <= mid)
			update(2 * ind + 1, l, mid, i, val);
		else
			update(2 * ind + 2, mid + 1, r, i, val);

		seg[ind] = (seg[2 * ind + 1] + seg[2 * ind + 2]) % MOD;
	}

	int query(int ind, int l, int r, int ql, int qr) {
		if (qr < l || r < ql) return 0;
		if (ql <= l && r <= qr) return seg[ind];

		int mid = (l + r) / 2;
		return (query(2 * ind + 1, l, mid, ql, qr) +
		        query(2 * ind + 2, mid + 1, r, ql, qr)) % MOD;
	}
};

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(NULL);

	int n;
	cin >> n;

	vector<int> v(n);
	for (int i = 0; i < n; i++) cin >> v[i];

	vector<int> comp = v;
	sort(comp.begin(), comp.end());
	comp.erase(unique(comp.begin(), comp.end()), comp.end());

	auto get = [&](int x) {
		return lower_bound(comp.begin(), comp.end(), x) - comp.begin();
	};

	int m = comp.size();
	sgtree sgt(m);

	int res = 0;

	for (int i = 0; i < n; i++) {
		int pos = get(v[i]);
		int cur = sgt.query(0, 0, m - 1, 0, pos - 1);
		int dp = (1 + cur) % MOD;
		sgt.update(0, 0, m - 1, pos, dp);
		res = (res + dp) % MOD;
	}

	cout << res << endl;
}
