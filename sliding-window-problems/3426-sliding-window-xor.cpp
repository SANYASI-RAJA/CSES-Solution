// Problem: Sliding Window Xor
// Link: https://cses.fi/problemset/task/3426
// Topic: Sliding Window Problems

#include <bits/stdc++.h>
using namespace std;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int n, k;
	cin >> n >> k;
	long long x, a, b, c;
	cin >> x >> a >> b >> c;

	deque<pair<int, int>> dq;
	long long res = 0;

	for (int i = 1; i <= n; ++i) {
		int v = x;
		int fs = i, sc = n - i + 1;
		int final = min({fs, sc, k});
		if (final % 2 == 1 )res = res ^ x;
		x = (a * x + b) % c;
	}

	cout << res;
	return 0;
}
