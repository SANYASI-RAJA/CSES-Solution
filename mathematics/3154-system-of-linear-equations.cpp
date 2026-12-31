// Problem: System of Linear Equations
// Link: https://cses.fi/problemset/task/3154
// Topic: Mathematics

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll MOD = 1e9 + 7;

ll power(ll a, ll b) {
	ll res = 1;
	while (b) {
		if (b & 1) res = res * a % MOD;
		a = a * a % MOD;
		b >>= 1;
	}
	return res;
}

ll inv(ll a) {
	return power(a, MOD - 2);
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(NULL);

	int n, m;
	cin >> n >> m;

	vector<vector<ll>> a(n, vector<ll>(m + 1));
	for (int i = 0; i < n; i++) {
		for (int j = 0; j <= m; j++) {
			cin >> a[i][j];
		}
	}

	int row = 0;
	vector<int> where(m, -1);

	for (int col = 0; col < m && row < n; col++) {
		int sel = row;
		for (int i = row; i < n; i++) {
			if (a[i][col] != 0) {
				sel = i;
				break;
			}
		}

		if (a[sel][col] == 0) continue;

		swap(a[sel], a[row]);
		where[col] = row;

		ll inv_pivot = inv(a[row][col]);

		for (int j = col; j <= m; j++) {
			a[row][j] = a[row][j] * inv_pivot % MOD;
		}

		for (int i = 0; i < n; i++) {
			if (i != row && a[i][col] != 0) {
				ll factor = a[i][col];
				for (int j = col; j <= m; j++) {
					a[i][j] = (a[i][j] - factor * a[row][j]) % MOD;
					if (a[i][j] < 0) a[i][j] += MOD;
				}
			}
		}

		row++;
	}

	vector<ll> ans(m, 0);

	for (int i = 0; i < m; i++) {
		if (where[i] != -1) {
			ans[i] = a[where[i]][m];
		}
	}

	for (int i = 0; i < n; i++) {
		ll sum = 0;
		for (int j = 0; j < m; j++) {
			sum = (sum + ans[j] * a[i][j]) % MOD;
		}
		if (sum != a[i][m]) {
			cout << -1 << '\n';
			return 0;
		}
	}

	for (int i = 0; i < m; i++) {
		cout << ans[i] << " ";
	}
	cout << '\n';
}
