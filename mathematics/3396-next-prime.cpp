// Problem: Next Prime
// Link: https://cses.fi/problemset/task/3396
// Topic: Mathematics

#include <bits/stdc++.h>
using namespace std;

using ll = long long;

vector<int> basePrimes;

void buildBasePrimes(int limit) {
	vector<bool> isPrime(limit + 1, true);
	isPrime[0] = isPrime[1] = false;

	for (int i = 2; i * i <= limit; i++) {
		if (isPrime[i]) {
			for (int j = i * i; j <= limit; j += i) {
				isPrime[j] = false;
			}
		}
	}

	for (int i = 2; i <= limit; i++) {
		if (isPrime[i]) basePrimes.push_back(i);
	}
}

ll nextPrime(ll n) {
	ll L = n + 1;
	ll R = n + 50000;

	vector<bool> isPrime(R - L + 1, true);

	for (ll p : basePrimes) {
		if (p * p > R) break;

		ll start = max(p * p, ((L + p - 1) / p) * p);

		for (ll j = start; j <= R; j += p) {
			isPrime[j - L] = false;
		}
	}

	for (ll i = 0; i <= R - L; i++) {
		if (isPrime[i] && (L + i) > 1) {
			return L + i;
		}
	}

	return -1;
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	buildBasePrimes(1000000);

	int t;
	cin >> t;

	while (t--) {
		ll n;
		cin >> n;
		cout << nextPrime(n) << '\n';
	}

	return 0;
}
