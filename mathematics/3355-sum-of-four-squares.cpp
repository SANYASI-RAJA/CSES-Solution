// Problem: Sum of Four Squares
// Link: https://cses.fi/problemset/task/3355
// Topic: Mathematics

#include <bits/stdc++.h>
using namespace std;

constexpr int MAX_N = 10000000;
constexpr int LIM    = 3162;
constexpr int MASK   = (1 << 12) - 1;
static int enc[MAX_N + 1];

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	fill(begin(enc), end(enc), -1);
	for (int c = 0; c <= LIM; ++c) {
		int c2 = c * c;
		for (int d = c;; ++d) {
			int s = c2 + d * d;
			if (s > MAX_N) break;
			if (enc[s] == -1) enc[s] = (c << 12) | d;
		}
	}

	int t; cin >> t;
	while (t--) {
		int n; cin >> n;
		bool ok = false;
		for (int a = 0; !ok; ++a) {
			int a2 = a * a;
			if (a2 > n) break;
			for (int b = a;; ++b) {
				int ab = a2 + b * b;
				if (ab > n) break;
				int code = enc[n - ab];
				if (code != -1) {
					int c = code >> 12;
					int d = code & MASK;
					cout << a << ' ' << b << ' ' << c << ' ' << d << '\n';
					ok = true;
					break;
				}
			}
		}
	}
	return 0;
}
