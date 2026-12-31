// Problem: Triangle Number Sums
// Link: https://cses.fi/problemset/task/3406
// Topic: Mathematics

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

bool isTriangular(ll x) {
	ll d = 1 + 8 * x;
	ll s = sqrt(d);
	return s * s == d && (s - 1) % 2 == 0;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(NULL);

	int t;
	cin >> t;
	while (t--) {
		ll n;
		cin >> n;

		if (isTriangular(n)) {
			cout << 1 << '\n';
			continue;
		}

		bool ok = false;
		for (ll k = 1;; k++) {
			ll T = k * (k + 1) / 2;
			if (T > n) break;
			if (isTriangular(n - T)) {
				ok = true;
				break;
			}
		}

		if (ok) cout << 2 << '\n';
		else cout << 3 << '\n';
	}
}
