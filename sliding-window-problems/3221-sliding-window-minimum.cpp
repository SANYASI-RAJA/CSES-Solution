// Problem: Sliding Window Minimum
// Link: https://cses.fi/problemset/task/3221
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
	long long ans = 0;

	for (int i = 0; i < n; ++i) {
		int v = x;
		while (!dq.empty() && dq.back().second >= v) dq.pop_back();
		dq.emplace_back(i, v);
		if (dq.front().first <= i - k) dq.pop_front();
		if (i >= k - 1) ans ^= dq.front().second;
		x = (a * x + b) % c;
	}

	cout << ans;
	return 0;
}
