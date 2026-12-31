// Problem: Multiplication Table
// Link: https://cses.fi/problemset/task/2422
// Topic: Additional Problems I

#include <bits/stdc++.h>
using namespace std;

long long solve(long long x, long long n)
{
	long long cnt = 0;
	for (long long i = 1; i <= n; i++)
	{
		cnt += min(n, (x / i));
	}
	return cnt;
}

int main()
{
	long long n; cin >> n;
	long long l = 0, h = n * n;
	while (h - l > 1) {
		long long mid = l + (h - l) / 2;
		if (solve(mid, n) < (n * n + 1) / 2) {
			l = mid;
		}
		else {
			h = mid;
		}
	}
	cout << l + 1 << endl;
}
