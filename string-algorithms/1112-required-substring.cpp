// Problem: Required Substring
// Link: https://cses.fi/problemset/task/1112
// Topic: String Algorithms

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
	int n;
	cin >> n;
	string p;
	cin >> p;
	int m = p.size();

	vector<int> lps(m);
	for (int i = 1; i < m; i++) {
		int j = lps[i - 1];
		while (j > 0 && p[i] != p[j]) j = lps[j - 1];
		if (p[i] == p[j]) j++;
		lps[i] = j;
	}

	vector<vector<int>> dp(n + 1, vector<int>(m, 0));
	dp[0][0] = 1;

	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			if (dp[i][j] == 0) continue;
			for (char c = 'A'; c <= 'Z'; c++) {
				int k = j;
				while (k > 0 && p[k] != c) k = lps[k - 1];
				if (p[k] == c) k++;
				if (k < m) {
					dp[i + 1][k] = (dp[i + 1][k] + dp[i][j]) % MOD;
				}
			}
		}
	}

	long long bad = 0;
	for (int j = 0; j < m; j++) bad = (bad + dp[n][j]) % MOD;

	long long total = 1;
	for (int i = 0; i < n; i++) total = (total * 26) % MOD;

	cout << (total - bad + MOD) % MOD << endl;
}
