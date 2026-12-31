// Problem: Permutation Rounds
// Link: https://cses.fi/problemset/task/3398
// Topic: Mathematics

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MAXN = 200005;
const int MOD = 1e9 + 7;

int n;
int p[MAXN];
bool vis[MAXN];

map<int, int> maxPower;

map<int, int> factorize(int x) {
	map<int, int> factors;
	for (int i = 2; i * i <= x; i++) {
		while (x % i == 0) {
			factors[i]++;
			x /= i;
		}
	}
	if (x > 1) factors[x]++;
	return factors;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	cin >> n;

	for (int i = 1; i <= n; i++) {
		cin >> p[i];
	}

	for (int i = 1; i <= n; i++) {
		if (!vis[i]) {
			int len = 0;
			int cur = i;

			while (!vis[cur]) {
				vis[cur] = true;
				cur = p[cur];
				len++;
			}

			map<int, int> f = factorize(len);

			for (auto &it : f) {
				maxPower[it.first] = max(maxPower[it.first], it.second);
			}
		}
	}

	ll ans = 1;

	for (auto &it : maxPower) {
		ll base = it.first;
		int exp = it.second;

		while (exp--) {
			ans = (ans * base) % MOD;
		}
	}

	cout << ans;

	return 0;
}
