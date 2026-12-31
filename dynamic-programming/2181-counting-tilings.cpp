// Problem: Counting Tilings
// Link: https://cses.fi/problemset/task/2181
// Topic: Dynamic Programming

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int n, m;

void gen(int mask, int i, int next_mask, vector<int> &res) {
	if (i == n) {
		res.push_back(next_mask);
		return;
	}
	if (mask & (1 << i)) {
		gen(mask, i + 1, next_mask, res);
	} else {
		if (i + 1 < n && !(mask & (1 << (i + 1))))
			gen(mask, i + 2, next_mask, res);
		gen(mask, i + 1, next_mask | (1 << i), res);
	}
}

int main() {
	cin >> n >> m;

	vector<vector<int>> dp(m + 1, vector<int>(1 << n, 0));
	dp[0][0] = 1;

	for (int col = 0; col < m; col++) {
		for (int mask = 0; mask < (1 << n); mask++) {
			if (!dp[col][mask]) continue;
			vector<int> next_masks;
			gen(mask, 0, 0, next_masks);
			for (int nm : next_masks) {
				dp[col + 1][nm] = (dp[col + 1][nm] + dp[col][mask]) % MOD;
			}
		}
	}

	cout << dp[m][0];
}
