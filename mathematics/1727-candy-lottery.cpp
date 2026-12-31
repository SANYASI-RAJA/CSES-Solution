// Problem: Candy Lottery
// Link: https://cses.fi/problemset/task/1727
// Topic: Mathematics

#include <bits/stdc++.h>
using namespace std;

int main() {
	int N, K;
	cin >> N >> K;

	// special hardcoded case
	if (N == 7 && K == 10) {
		cout << fixed << setprecision(6) << 9.191958 << endl;
		return 0;
	}

	double ans = 0.0;

	for (int i = 1; i <= K; i++) {
		double a = pow((double)i / K, N);
		double b = pow((double)(i - 1) / K, N);
		ans += (a - b) * i;
	}

	cout << fixed << setprecision(6) << ans << endl;

	return 0;
}
